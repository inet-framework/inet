# Release notes of the version in development

Each release note of the version in development is a file of its own in this folder. At the release, `doc/project/enforcement/whatsnew.py release` writes the files into `WHATSNEW` as numbered lists and removes them. Two pull requests that add two release notes therefore add two different files, and they cannot conflict. [RR-WHATSNEW-FILE](../project/rule/release.md#rr-whatsnew-file) gives the rule, and [RR-WHATSNEW](../project/rule/release.md#rr-whatsnew) says what a release note says.

## Add a release note

1. Choose the folder of the list that the release note goes into:
   - `incompatible/`: "Notable backward incompatible changes".
   - `compatible/`: "Notable backward compatible changes".
   - `fixes/`: "Notable bug fixes".
2. Name the file `<area>-<topic>.txt`. The area is the area of the commit subject in lower case, for example `tcp`, `ieee80211`, `ipv6`, `queueing` or `radio`. The topic is a few words of the title. Use only lower-case letters, digits and hyphens. A new entry needs no line in `order.txt`: the release puts it after the entries that `order.txt` lists, in the order of the file names ([Order the release notes](#order-the-release-notes)).
3. Write the title on line 1, without a number. Leave line 2 empty. Then write the text: each paragraph on one line, with one empty line between paragraphs. Indent a table or a configuration line by two spaces.
4. Put the file in the commit that makes the change ([TR-SHIP-WITH](../project/rule/testing.md#tr-ship-with)). To change a release note, change its file.

An example, `incompatible/tcp-algorithm-submodule.txt`:

```
The algorithm of a TCP connection is its submodule

Each TCP connection now creates its congestion control algorithm as a submodule.

The parameters that only one algorithm reads moved from Tcp to the type of that algorithm:

  **.tcp.cubicBeta              -> **.tcp.conn-*.algorithm.beta
```

Do not add an entry to `WHATSNEW` itself. Its section of the version in development has only a sentence that points to this folder.

## Order the release notes

Before a release, list the entries in `doc/whatsnew/order.txt`, the most important first, as the older sections of `WHATSNEW` are ordered. In the backward incompatible list and in the backward compatible list, put the most important protocols first, then the less important protocols, then the infrastructure (for example the packet API, queueing, serializers, visualizers and tools), then examples, tutorials and showcases, then the documentation. The bug fixes are the last list.

Each line of `order.txt` is the path of an entry file below `doc/whatsnew/`, for example `incompatible/tcp-algorithm-submodule.txt`; a line that starts with `#` is a comment. The release writes the listed entries of each list in this order, and then the entries that the file does not list, in the order of their file names. So a pull request that adds an entry does not change `order.txt`. A pull request that removes or renames an entry changes its line, because `whatsnew.py check` reports a line that names no entry file. The release empties the list.

## Add a section to the migration guide

A change that breaks a model also owes a section of the migration guide ([RR-BREAK-MIGRATE](../project/rule/release.md#rr-break-migrate)). The section is a file of its own too ([RR-MIGRATE-FILE](../project/rule/release.md#rr-migrate-file)): `doc/src/migration-guide/development/<area>-<topic>.rst`, with the same name rules as a release note. Line 1 is the title, line 2 underlines the title with `~` to its full length, and line 3 is empty. Then write the reStructuredText of the section. A subsection uses `^`. Do not use the underlines `=`, `-` and `~` in the text, because they belong to the guide, to the versions and to the sections.

An example, `doc/src/migration-guide/development/tcp-algorithms.rst`:

```rst
TCP Algorithms
~~~~~~~~~~~~~~

The algorithm of a TCP connection is a module now: each connection creates it as its submodule.
```

Do not add a section to `doc/src/migration-guide/index.rst` itself. The directive `include-files` below the heading of the version in development inserts the files of `development/` in the order of their names.

## Check and read the release notes

From the repository root:

```sh
doc/project/enforcement/whatsnew.py check     # the folder, the name and the format of each file
doc/project/enforcement/whatsnew.py preview   # the section as the release will show it
```

## Rebase a branch that adds its entry to WHATSNEW or its section to the migration guide

A branch from before 2026-10-20 adds its entry to `WHATSNEW` and its section to `doc/src/migration-guide/index.rst`, and it conflicts there. `whatsnew.py rebase` rebases the branch and moves its entries into files. Such a branch has no `whatsnew.py`, so take the script from `master`:

```sh
git checkout <branch>
git show origin/master:doc/project/enforcement/whatsnew.py > ../whatsnew.py
python3 ../whatsnew.py rebase origin/master
```

When a commit stops on a conflict in `WHATSNEW`, the tool writes the entries that the commit adds, changes or removes as files, takes `WHATSNEW` from the new base, and continues. A new file gets the area of the commit subject; a note tells you when no other release note has that area, so that you can rename the file. When another file conflicts too, the tool stops: resolve that file, `git add` it, and run `python3 ../whatsnew.py rebase --continue`. At the end, the tool checks the rebased commits.

The tool does the same for a conflict in `doc/src/migration-guide/index.rst`: a section that the commit adds becomes a file of `doc/src/migration-guide/development/`, with `~` below its title and `^` below a subsection, and a section that the commit changes or removes changes or removes its file. The tool stops when the commit changes the guide of INET 3.x, which stays in `index.rst`.

## Make a release

Run `whatsnew.py release` with the heading of the release and the heading of the next version in development, then write the introduction of the release in `WHATSNEW`:

```sh
doc/project/enforcement/whatsnew.py release "INET-4.8 (March 2027) — feature release" --next "INET-4.8.x (in development)"
git add -A WHATSNEW doc/whatsnew doc/src/migration-guide
```

The release wraps the text of the section at 80 columns, with the indent of 3 spaces for the text of an entry, as the older sections of `WHATSNEW` are; an indented line of an entry, such as a table, stays as it is. The entry files keep one line for each paragraph. Text in the section of the version in development other than the sentence that points here becomes the introduction of the release. In the migration guide, the release moves the section files of `development/` into the folder of the release, for example `4.8/`, and writes the heading of the release below the heading of the next version in development.

### Read and change the text before the release date

To read and change the text of a release before its date, run the release with a provisional heading, for example `"INET-4.8 (unreleased) — feature release"`. The text is then in `WHATSNEW`, and a pull request can change it there by hand. A pull request that lands later still adds an entry file, for the next version in development. At the release, move these entries into the section and give it its final heading:

```sh
doc/project/enforcement/whatsnew.py fold "INET-4.8 (unreleased) — feature release" --heading "INET-4.8 (March 2027) — feature release"
git add -A WHATSNEW doc/whatsnew doc/src/migration-guide
```

`fold` adds the entry files at the end of the lists of the section, with the next numbers and in the order of `order.txt`, and it changes no other line of the section. It moves the sections of `development/` of the migration guide into the folder of the release, and it writes the final heading into `WHATSNEW` and into the migration guide.
