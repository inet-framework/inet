#!/usr/bin/env python3

import unittest

import check_exports


OSTREAM = "std::basic_ostream<char, std::char_traits<char> >&"


class CheckExportsTest(unittest.TestCase):
    def check(self, headers, symbols, undeclared=()):
        """The findings for the hidden symbols of the unit inet/a/A."""
        texts = {"inet/a/" + name: "namespace inet {\n" + text + "\n}\n" for name, text in headers.items()}
        found = check_exports.analyze([("inet/a/A", s) for s in symbols], {"inet/a/A": set(undeclared)},
                                      check_exports.Headers(texts))
        return sorted((path, line) for path, line, _ in found)

    def test_a_class_without_the_macro_is_one_finding(self):
        self.assertEqual(self.check({"A.h": "class A : public B {\n};"}, ["inet::A::f(int)", "vtable for inet::A"]),
                         [("inet/a/A.h", 2)])

    def test_a_class_that_no_header_has_is_private(self):
        self.assertEqual(self.check({"A.h": "class INET_API A {};\nvoid f(int i);"}, ["inet::ADescriptor::f(int) const"]), [])

    def test_a_class_with_the_name_of_an_exported_class_is_found(self):
        headers = {"A.h": "namespace quic {\nclass Path {};\n}", "B.h": "class INET_API Path {};"}
        self.assertEqual(self.check(headers, ["inet::quic::Path::f()"]), [("inet/a/A.h", 3)])

    def test_a_function_without_the_macro_is_found(self):
        self.assertEqual(self.check({"A.h": "int f(int i);"}, ["inet::f(int)"]), [("inet/a/A.h", 2)])

    def test_the_overload_without_the_macro_is_found(self):
        self.assertEqual(self.check({"A.h": "INET_API int f(int i);\nint f(const Coord& c);"}, ["inet::f(inet::Coord const&)"]),
                         [("inet/a/A.h", 3)])

    def test_a_variable_without_the_macro_is_found(self):
        self.assertEqual(self.check({"A.h": "extern int v;"}, ["inet::v"]), [("inet/a/A.h", 2)])

    def test_a_variable_that_a_header_defines_passes(self):
        self.assertEqual(self.check({"A.h": "int v = 1;"}, ["inet::v"]), [])

    def test_a_friend_operator_of_a_nested_class_is_found(self):
        self.assertEqual(self.check({"A.h": "class INET_API A {\n  struct Key {};\n  friend std::ostream& operator<<(std::ostream& o, const Key& k);\n};"},
                                    [f"inet::operator<<({OSTREAM}, inet::A::Key const&)"]), [("inet/a/A.h", 4)])

    def test_a_function_private_to_its_file_passes(self):
        self.assertEqual(self.check({"B.h": "int f(int i);"}, ["inet::f(int)"], ["f"]), [])

    def test_a_source_file_without_its_own_header_is_found(self):
        self.assertEqual(self.check({"A.h": "int f(int i);"}, ["inet::f(int)"], ["f"]), [("inet/a/A.h", 2)])

    def test_the_macro_does_not_help_a_source_file_without_its_own_header(self):
        self.assertEqual(self.check({"A.h": "INET_API int f(int i);"}, ["inet::f(int)"], ["f"]), [("inet/a/A.h", 2)])

    def test_a_private_overload_of_a_declared_operator_passes(self):
        self.assertEqual(self.check({"A.h": "INET_API std::ostream& operator<<(std::ostream& o, const Key& k);"},
                                    [f"inet::operator<<({OSTREAM}, inet::Route const&)"], ["operator<<"]), [])

    def test_the_exempt_headers_and_names_pass(self):
        headers = check_exports.Headers({"inet/common/Macho.h": "namespace inet {\nclass Alias {};\n}",
                                         "inet/a/A_m.h": "namespace omnetpp {\ntemplate<> A *fromAnyPtr(any_ptr ptr);\n}"})
        symbols = [("inet/common/Macho", "inet::Alias::f()"),
                   ("inet/a/A_m", "inet::A* omnetpp::fromAnyPtr<inet::A>(omnetpp::any_ptr)")]
        self.assertEqual(dict(check_exports.analyze(symbols, {}, headers)), {})

    def test_the_scopes_of_a_symbol(self):
        for symbol, scopes in {"inet::a::f(int)": ["inet", "a", "f"],
                               "inet::A<b::C>::operator()(int) const": ["inet", "A", "operator()"],
                               "void inet::f<inet::A>(inet::A const&)": ["inet", "f"],
                               "inet::names[abi:cxx11]": ["inet", "names"]}.items():
            self.assertEqual(check_exports.symbol_scopes(symbol), (scopes, False))
        self.assertEqual(check_exports.symbol_scopes("non-virtual thunk to inet::A::f()"), (["inet", "A", "f"], False))


if __name__ == "__main__":
    unittest.main()
