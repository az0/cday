# CDAY Calendar-Almanac

CDAY is a calendar-almanac originally written by Andrew Ziem in the late
1990s and early 2000s. This repository preserves the CVS history
and selected historical releases.

The project is no longer actively maintained. The C and PHP code may
require older tools to build or run.

## Layout

- `cdayc/`: C command-line program, wxWidgets interface, documentation,
  release notes, and packaging material.
- `cdaylib/`: event libraries, schemas, tests, and third-party event data.
- `cdayphp/`: PHP web almanac.
- `historycrawler/`: experimental history crawler.
- `pre-cvs/v1.15-os2/`: documentation and event libraries
  from the 1999 v1.15 OS/2 binary distribution.
- `pre-cvs/cday116s/`: the 1999 CDAY 1.16 source release, preserved as a
  complete snapshot. The nested `SRC.ZIP` was unpacked for readability.

The tag-like CVS refs are branches produced by `cvs-fast-export`. Several
represent partial or synthetic CVS tag commits rather than normal whole-
repository release tags.

## Timeline

- **1997** · The earliest surviving files include a Telegard BBS script and an
  event library.
- **1998** · Eleven monthly event libraries survive from November.
- **1999** · CDAY versions 1.15 and 1.16 were released.
- **April 2003** · The surviving CVS history begins.
- **January 2009** · The last five CVS commits were made on January 4.
- **2026** · The CVS history and earlier releases were brought together in Git.

### How to read the early dates

The four commits dated 1997 and 1998 are partial snapshots based on file
modification dates in the 1.15 OS/2 ZIP. They group surviving files by day
under their later release paths. The dates do not establish when work began
or when a version shipped. The March library in the ZIP dates to 1999.

The two 1999 commits are synthetic snapshots reconstructed from release
archives. The 1.15 [manual](pre-cvs/v1.15-os2/DOC/CDAY_DOC.TXT) gives
March 18, while [FILE_ID.DIZ](pre-cvs/v1.15-os2/FILE_ID.DIZ) gives
February 18. The snapshot follows the manual's explicit release date.
For 1.16 the [manual](pre-cvs/cday116s/DOC/CDAY_DOC.TXT) and
[FILE_ID.DIZ](pre-cvs/cday116s/FILE_ID.DIZ) both give July 1.
All six early snapshots use noon UTC because the exact times are unknown.

A 2026 merge links the six snapshots to `master`. Run
`git log --before=2003-01-01` to see them or
`git log --first-parent` to follow the recovery work back through CVS.
The `pre-cvs/` directory appears only in the snapshots and recovery work.

## Recovered data

Bruce T. Goldman compiled the birthdays, deaths, and historical events in
[`cdaylib/goldman/`](cdaylib/goldman/). Andrew Ziem converted the data to
Patrick Kincaid's TODAY format for CDAY. The original project described
the data as public domain. The files contain no license notice.

The reconstructed conversion uses July 5, 2003, the date on all three
archived ZIP members. Each matches its corresponding file here byte for
byte. A 2026 merge connects this snapshot to the recovered libraries.

`cdaylib/today.dev` is December data. It retains its historical misnomer
because the Windows installer shipped it under that name.

## Licensing

Licensing varies by component. `cdayc` and `cdayphp` include GPL license
text, while the event libraries include GFDL license text. Portions of the
source and data were contributed by or derived from other authors and
belong to their respective authors. Review the license notice in each
component before reuse.
