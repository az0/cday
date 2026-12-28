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
- `pre-cvs/cday116s/`: the 1999 CDAY 1.16 source release, preserved as a
  complete snapshot. The nested `SRC.ZIP` was unpacked for readability.

The tag-like CVS refs are branches produced by `cvs-fast-export`. Several
represent partial or synthetic CVS tag commits rather than normal whole-
repository release tags.

## Recovered data

`cdaylib/goldman/` contains the Goldman `B.all`, `D.all`, and `S.all`
event libraries recovered from `cday.7z`. The original project described
these libraries as public domain, although the files themselves do not
carry a license notice.

`cdaylib/today.dev` is December data. It retains its historical misnomer
because the Windows installer shipped it under that name.

## Licensing

Licensing varies by component. `cdayc` and `cdayphp` include GPL license
text, while the event libraries include GFDL license text. Portions of the
source and data were contributed by or derived from other authors and
belong to their respective authors. Review the license notice in each
component before reuse.
