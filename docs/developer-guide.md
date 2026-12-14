# Developer Guide

This guide describes the source layout, build targets, validation, and on-disk formats for contributors.

## Prerequisites

- GCC and GNU Make
- GTK 3 development headers and `pkg-config` to build the desktop interface

## Build targets

```bash
make          # build console app (lms)
make run      # build and launch console app
make ui       # build GTK app (lms-ui)
make run-ui   # build and launch GTK app
make clean    # remove generated executables
```

The console target does not require GTK. The desktop target compiles `gtk_lms.c` with `regex.c` and `time.c` and links GTK 3.

## Source map

| File | Responsibility |
| --- | --- |
| `library_M_S.c` | Console menu and dispatch |
| `gtk_lms.c` | GTK window, tabs, forms, table views, and desktop file operations |
| `ui.c` | Console input helpers and terminal messages |
| `myfunctions.h` | Shared book/user structures and function declarations |
| `add_book.c`, `add_user.c` | Console create operations |
| `issue.c`, `Return_book.c` | Console loan operations and log updates |
| `search_book.c`, `Search_user.c`, `display_info.c`, `remove_user.c` | Console browse, search, and remove operations |
| `regex.c` | Common validation functions |
| `time.c` | Timestamp formatting |

The interfaces share the text-file formats and validation/time helpers. CRUD and loan workflows are implemented separately for the console and GTK frontends; update both implementations when changing behavior.

## Data formats

Records are UTF-8/ASCII-compatible lines using pipe-delimited key/value fields:

```text
Book.txt:       Id:<id>|Name:<name>|Author:<author>|Genre:<genre>|Copies:<integer>
user.txt:       Id:<id>|Name:<name>|Email:<email>|Number:<phone>
issue_log.txt:  Id:<id>|Name:<name>|Author:<author>|Genre:<genre>|UId:<user-id>
```

`history_log.txt` contains human-readable issue and return entries with timestamps, rather than machine-readable pipe-delimited records. The timestamp is produced by `get_time` in `time.c`.

The parsers use `|` as a field separator and do not implement escaping. Keep it out of record values unless the storage format is extended consistently across both interfaces. The text files are the source of truth; GTK list stores are refreshed views of those files.

## Validation

`regex.c` provides the shared POSIX regular-expression checks:

| Field | Rule |
| --- | --- |
| ID | One or more digits |
| Name | Starts with a letter; remaining characters are letters or spaces |
| Genre | Starts with a letter; at least three characters using letters, spaces, or hyphens |
| Email | Alphanumeric local part, alphabetic domain, and 2-or-more-letter suffix |
| Phone | Exactly 10 digits, beginning with `9` |
| Copies | Integer from 1 through 100,000 when adding a book |

Desktop forms and console prompts display validation errors before writing new records.

## Implementation notes

- Run the binaries from the repository directory; data paths are relative to the current working directory.
- Loan operations rewrite catalogue or active-loan files through temporary files. Keep the existing record format when changing those operations.
- The text-file storage is intended for a single local application instance; it does not provide database transactions or concurrent-writer coordination.
- When changing record fields, update the corresponding `sscanf`/`fprintf` formats in both frontends and account for existing data files.

Before submitting changes, build the console app and, when GTK is available, the desktop app:

```bash
make
make ui
```
