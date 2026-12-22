#!/usr/bin/env python3
"""The export gate: what a header of INET declares, the INET library exports.

On Windows a DLL exports only what INET_API marks. Code that a header declares without INET_API
compiles everywhere and links inside INET, and then fails to link in a project that uses INET as a
library. The Windows build of INET cannot show this, because it links nothing against INET.

On Linux, OPP_DLLEXPORT is visibility("default"). This gate therefore compiles each source file with
-fvisibility=hidden: a symbol that has a definition outside a class body, that a header declares, and
that is still hidden, has no INET_API. Clang tells which definitions no declaration precedes. They are
private to their file and are not findings, unless the header of the same name declares them: a source
file that does not include its own header gets the same warning, and its definition does not get the
INET_API of the header either.

The gate sees only the enabled features. It writes into a temporary folder and leaves out/ alone.
Run it through check-exports.sh. Exit 0 = clean, 1 = findings, 2 = the gate could not run.
"""
import argparse, collections, concurrent.futures, glob, os, re, shlex, subprocess, sys, tempfile

# Declared in a header, and deliberately not exported: header pattern -> reason.
EXEMPT_HEADERS = {
    r"3rdparty/": "a bundled library, private to INET",
    r"inet/transportlayer/tcp_lwip/lwip/": "a bundled library, private to INET",
    r"inet/common/Macho\.h": "a bundled state machine library; its macros cannot carry INET_API",
    r"inet/routing/bgpv4/BgpFsm\.h": "the states that the Macho macros declare, private to BGP",
}

# opp_msgc declares the specializations of fromAnyPtr for each message, without the export macro.
EXEMPT_NAMES = {"fromAnyPtr"}

SPECIAL = re.compile(r"^(?:vtable|typeinfo name|typeinfo|VTT|construction vtable|guard variable) for |"
                     r"^(?:non-virtual|virtual|covariant return) thunk to ")
WARNING = re.compile(r"warning: no previous (?:prototype for function|extern declaration for non-static variable) '(.+?)'")
CLASS = re.compile(r"\b(?:class|struct|union)\s+(INET_API\s+)?(?:\w+::)*(\w+)\s*(?:final\s*)?(?:<[^;{}]*>\s*)?(?=\{|:(?!:))")


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m[0].count("\n"), text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def split_scopes(name):
    """'a::b<c::d>::e' -> ['a', 'b', 'e']; template arguments are dropped."""
    parts, depth, current = [], 0, ""
    i = 0
    while i < len(name):
        c = name[i]
        if c == "<":
            depth += 1
        elif c == ">":
            depth -= 1
        elif depth == 0 and name.startswith("::", i):
            parts.append(current)
            current = ""
            i += 2
            continue
        elif depth == 0:
            current += c
        i += 1
    return parts + [current]


def symbol_scopes(demangled):
    """The scopes and the name of a demangled symbol, and whether it is the vtable or the like of a class."""
    name = re.sub(r"\[abi:\w+\]", "", demangled)
    special = SPECIAL.match(name)
    if special:
        name = name[special.end():]
        if special[0].endswith("for "):
            return split_scopes(name), True
    name = name.replace("(anonymous namespace)", "{anonymous}")
    operator = re.search(r"\boperator\b", name)
    if operator:
        rest = name[operator.end():]
        symbol = re.match(r"\s*(\(\)|[^\w\s(]+|[^(]+)", rest)
        head, last = name[:operator.start()], "operator" + (symbol[1].strip() if symbol else "")
    else:
        # the parameter list starts at the first parenthesis outside template arguments
        depth, end = 0, len(name)
        for i, c in enumerate(name):
            depth += (c == "<") - (c == ">")
            if c == "(" and depth == 0:
                end = i
                break
        head, last = name[:end], None
    # a template function is demangled with its return type in front
    depth = 0
    for i in range(len(head) - 1, -1, -1):
        depth += (head[i] == ">") - (head[i] == "<")
        if head[i] == " " and depth == 0:
            head = head[i + 1:]
            break
    scopes = split_scopes(head)
    if last is not None:
        scopes[-1] = last
    return scopes, False


class Headers:
    def __init__(self, texts):
        self.texts = {path: strip_comments(text) for path, text in texts.items()}
        self.classes = collections.defaultdict(list)
        self.words = collections.defaultdict(set)
        self.namespaces = {""}
        for path, text in self.texts.items():
            for m in CLASS.finditer(text):
                self.classes[m[2]].append((path, text.count("\n", 0, m.start()) + 1, bool(m[1])))
            for m in re.finditer(r"\bnamespace\s+([\w:]+)\s*\{", text):
                self.namespaces.update(m[1].split("::"))
            for word in set(re.findall(r"\w+", text)):
                self.words[word].add(path)

    @staticmethod
    def nearest(paths, unit):
        return max(sorted(paths), key=lambda p: (os.path.splitext(p)[0] == unit, len(os.path.commonprefix([p, unit]))))

    def find_class(self, name, unit):
        places = [p for p in self.classes.get(name, []) if not p[2]]
        if not places:
            return None
        path = self.nearest({p[0] for p in places}, unit)
        return next(p[:2] for p in places if p[0] == path)

    def find_name(self, name, unit, types=(), own_header_only=False):
        """The place that most likely declares a function or a variable; types are words of its signature."""
        token = re.compile(r"\boperator\s*" + re.escape(name[len("operator"):]) + r"\s*\(" if name.startswith("operator")
                           else r"\b" + re.escape(name) + r"\s*[(\[;=]")
        candidates = []
        for path in self.words.get("operator" if name.startswith("operator") else name, ()):
            if own_header_only and os.path.splitext(path)[0] != unit:
                continue
            text = self.texts[path]
            for m in token.finditer(text):
                start = max(text.rfind(c, 0, m.start()) for c in ";{}") + 1
                stop = min((i for i in (text.find(";", m.end() - 1), text.find("{", m.end() - 1)) if i >= 0), default=len(text))
                declaration = text[start:stop]
                if ("INET_API" in declaration and not own_header_only) or text[stop:stop + 1] != ";" or re.search(r"\b(return|EV\w*|throw)\b", declaration):
                    continue
                if "=" in text[m.end() - 1:stop] and "(" not in declaration and "extern" not in declaration:
                    continue  # a definition in a header: each library that includes it has its own copy
                candidates.append((sum(bool(re.search(r"\b%s\b" % t, declaration)) for t in types),
                                   os.path.splitext(path)[0] == unit, len(os.path.commonprefix([path, unit])),
                                   path, text.count("\n", 0, m.start()) + 1))
        return max(candidates)[3:5] if candidates else None


def last_parameter_type(demangled):
    """'f(std::ostream&, inet::A::B const&)' -> 'B'"""
    parameters = demangled[demangled.rfind("operator"):].split("(", 1)[-1].rsplit(")", 1)[0]
    depth, start = 0, 0
    for i, c in enumerate(parameters):
        depth += (c in "<(") - (c in ">)")
        if c == "," and depth == 0:
            start = i + 1
    return re.sub(r"\bconst\b|[&*\s]", "", split_scopes(parameters[start:])[-1])


def exempt(path):
    return any(re.match(p, path) for p in EXEMPT_HEADERS)


def analyze(symbols, undeclared, headers):
    """symbols: (unit, demangled name) of each hidden definition; undeclared: unit -> names with no earlier
    declaration. Returns {(path, line, what): number of symbols}."""
    findings = collections.Counter()
    for unit, demangled in symbols:
        if "{lambda" in demangled or "(anonymous namespace)" in demangled:
            continue
        scopes, is_class = symbol_scopes(demangled)
        owner = scopes[-1] if is_class else scopes[-2] if len(scopes) > 1 else ""
        if is_class or owner in headers.classes:
            place = headers.find_class(owner, unit)
            what = "class " + owner
        elif owner not in headers.namespaces or scopes[-1] in EXEMPT_NAMES:
            continue  # a member of a class that no header has, or a name private to its file
        else:
            types = re.findall(r"\w+", demangled[demangled.find("("):]) if "(" in demangled else ()
            own_header_only = scopes[-1] in undeclared.get(unit, ())
            place = headers.find_name(scopes[-1], unit, [t for t in types if t[0].isupper()], own_header_only)
            if place and own_header_only and scopes[-1].startswith("operator"):
                # a header can declare one overload of an operator while another one is private to the file
                line = headers.texts[place[0]].split("\n")[place[1] - 1]
                if not re.search(r"\b%s\b" % re.escape(last_parameter_type(demangled)), line):
                    place = None
            what = demangled
            if place and own_header_only and "INET_API" in headers.texts[place[0]].split("\n")[place[1] - 1]:
                what += " (the source file does not include this header)"
        if place and not exempt(place[0]):
            findings[place + (what,)] += 1
    return findings


def cannot_run(message):
    print("check-exports: " + message, file=sys.stderr)
    sys.exit(2)


def build_setup(mode):
    """The compiler, its flags and the source files, as the makefile of src has them."""
    result = subprocess.run(["make", "-C", "src", "-n", "MODE=" + mode], capture_output=True, text=True)
    lines = result.stdout.split("\n")
    command = next((lines[i + 1] for i, line in enumerate(lines) if "COMPILING with:" in line), None)
    if command is None:
        cannot_run("'make -C src -n' gives no compiler command; run 'make makefiles' first\n" + result.stderr)
    words, skip = [], False
    for word in shlex.split(command):
        if skip:
            skip = False
        elif word in ("-MF", "-include"):
            skip = True
        elif word not in ("ccache", "-c", "-MMD", "-MP", "-Wall") and not word.startswith(("-g", "-fstandalone-debug")):
            words.append(word)
    objects = re.search(r"^OBJS = ((?:.*\\\n)*.*)", open("src/Makefile").read(), re.M)[1]
    units = [u for u in re.findall(r"\$O/(\S+)\.o", objects) if os.path.exists("src/%s.c" % u) is False]
    words += ["-fvisibility=hidden", "-Wno-everything", "-Wmissing-prototypes", "-Wmissing-variable-declarations",
              "-fno-color-diagnostics"]
    return words, units


def precompile(words, folder):
    """Most of the time of a unit goes into these headers. They also hide a header that uses INET_API and does not
    include INETDefs.h; a normal build without a precompiled header, as in CI, finds that."""
    header = os.path.join(folder, "common.h")
    with open(header, "w") as f:
        f.write('#include "inet/common/INETDefs.h"\n#include "inet/common/packet/Packet.h"\n')
    if subprocess.run(words + ["-x", "c++-header", header, "-o", header + ".pch"], cwd="src").returncode:
        cannot_run("the common headers do not compile")
    return words + ["-include-pch", header + ".pch"]


def compile_unit(words, unit, folder):
    target = os.path.join(folder, unit.replace("/", "@") + ".o")
    result = subprocess.run(words + ["-c", unit + ".cc", "-o", target], cwd="src", capture_output=True, text=True)
    if result.returncode:
        return unit, None, result.stderr
    table = subprocess.run(["readelf", "-sW", target], capture_output=True, text=True, check=True).stdout
    os.remove(target)
    names = [f[7] for f in map(str.split, table.split("\n"))
             if len(f) >= 8 and f[4] == "GLOBAL" and f[5] == "HIDDEN" and f[6] != "UND"]
    return unit, names, {n.replace(" ", "") for n in WARNING.findall(result.stderr)}


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("paths", nargs="*", help="report only the headers under these paths")
    parser.add_argument("--mode", default="debug")
    parser.add_argument("-j", "--jobs", type=int, default=os.cpu_count())
    args = parser.parse_args()

    words, units = build_setup(args.mode)
    if subprocess.run(["make", "src/inet/features.h"], stdout=subprocess.DEVNULL).returncode:
        cannot_run("src/inet/features.h does not build")
    if subprocess.run(["make", "-C", "src", "MODE=" + args.mode, "msgheaders"], stdout=subprocess.DEVNULL).returncode:
        cannot_run("the message headers do not build")

    hidden, undeclared, failed = [], {}, []
    with tempfile.TemporaryDirectory() as folder, concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        words = precompile(words, folder)
        for unit, names, extra in pool.map(lambda u: compile_unit(words, u, folder), units):
            if names is None:
                failed.append((unit, extra))
            else:
                hidden += [(unit, n) for n in names]
                undeclared[unit] = extra
    if failed:
        for unit, error in failed[:5]:
            print("src/%s.cc does not compile:\n%s" % (unit, error[:2000]), file=sys.stderr)
        print("check-exports: %d of %d files do not compile" % (len(failed), len(units)), file=sys.stderr)
        return 2

    demangled = subprocess.run(["c++filt"], input="\n".join(n for _, n in hidden), capture_output=True, text=True, check=True).stdout.split("\n")
    paths = [os.path.relpath(p, "src") for p in glob.glob("src/**/*.h", recursive=True)]
    headers = Headers({p: open("src/" + p, encoding="utf-8", errors="replace").read() for p in paths})
    findings = analyze([(u, d) for (u, _), d in zip(hidden, demangled)], undeclared, headers)

    wanted = [os.path.normpath(p) for p in args.paths]
    count = 0
    for (path, line, what), number in sorted(findings.items()):
        path = "src/" + path
        if wanted and not any(path == w or path.startswith(w + "/") for w in wanted):
            continue
        count += 1
        print("%s:%d: no INET_API: %s" % (path, line, what) + (" (%d symbols)" % number if number > 1 else ""))
    print("check-exports: %d findings, %d files compiled" % (count, len(units)))
    return 1 if count else 0


if __name__ == "__main__":
    sys.exit(main())
