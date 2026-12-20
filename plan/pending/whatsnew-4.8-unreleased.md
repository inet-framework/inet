# The INET 4.8 release notes in WHATSNEW before the release

## Summary

The 4.8 release notes are 43 entry files in `doc/whatsnew/` ([plan/done/whatsnew-4.8.md](../done/whatsnew-4.8.md)), and `whatsnew.py release` writes them into `WHATSNEW` only at the release. The release is near, and the owner needs the text of the release in `WHATSNEW` now, to read it and to make small changes in plain text. Changes still land every day, and their release notes must get into 4.8 too.

This plan writes the 4.8 section into `WHATSNEW` now, with a provisional heading, and adds a command that moves the later entries into that section at the release.

## Facts

- Revision: `origin/master` e69694208d (2026-12-20). Branch `topic/whatsnew-4.8-unreleased`, worktree `/home/levy/workspace/inet-whatsnew-4.8-unreleased`.
- `whatsnew.py release HEADING --next NEXT` writes the section HEADING, puts the heading NEXT of the next version in development above it, removes the entry files, moves the sections of the migration guide from `development/` into the folder of the version (`4.8/`) and writes the heading into `doc/src/migration-guide/index.rst`. It refuses a heading without a version such as `INET-4.8`, and a second release into an existing version folder.
- `whatsnew.py check` accepts a change of a released section of `WHATSNEW` (test `test_a_change_of_a_released_section_passes`), so a later pull request can change the 4.8 text by hand.
- After the release step, a pull request that adds an entry adds a file for the version in development, "INET-4.8.x (in development)", as before.

## Decisions

- **W-1** The release step runs now with the heading "INET-4.8 (unreleased) — feature release" and the next heading "INET-4.8.x (in development)". The owner reads and changes the 4.8 text in `WHATSNEW` directly.
- **W-2** A new command `whatsnew.py fold SECTION [--heading HEADING]` moves the entry files into the released section SECTION: at the end of each of its lists, with the next numbers, in the order of `order.txt`, and a list that the section does not have yet in its place among the three lists. It moves the sections of `development/` of the migration guide into the folder of the version, and it empties `order.txt`. With `--heading`, it gives the section its final heading in `WHATSNEW` and in the migration guide. It changes no line of the section that it does not add, so the changes by hand stay.
- **W-3** At the release: `whatsnew.py fold "INET-4.8 (unreleased) — feature release" --heading "INET-4.8 (<month> <year>) — feature release"`.

## Steps

1. [x] `whatsnew.py fold` with tests, the README and the rule RR-WHATSNEW-FILE. Commit.
2. [x] The release step with the provisional heading. Commit.
3. [x] Check: `whatsnew.py check`, the enforcement tests, a trial fold in a scratch worktree, `check-pull-request.sh` with the checker of `master`. Move this plan to `plan/done/`. Land through a pull request.

## Results

- `whatsnew.py fold` exists, with 3 new tests; the enforcement tests pass.
- `WHATSNEW` has the section "INET-4.8 (unreleased) — feature release" with the 43 entries, and the 42 migration guide sections are in `doc/src/migration-guide/4.8/`. The version in development is "INET-4.8.x (in development)", and `doc/whatsnew/` has no entry file and an empty `order.txt`.
- A trial fold in a scratch worktree with one late fix gave it the number 6 of the bug fixes, wrapped, and the final heading; `whatsnew.py check` passed before and after it.
- After the release step, `doc/whatsnew/incompatible/`, `compatible/` and `fixes/` do not exist, because git keeps no empty folder. A pull request that adds an entry creates its folder.

## At the release

```sh
doc/project/enforcement/whatsnew.py fold "INET-4.8 (unreleased) — feature release" --heading "INET-4.8 (<month> <year>) — feature release"
git add -A WHATSNEW doc/whatsnew doc/src/migration-guide
```

Check the CI sentence of the introduction then (OMNeT++ 6.5, Ubuntu 26.04, clang 21).
