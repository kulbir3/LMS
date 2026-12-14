# Library Management System

A lightweight library manager written in C, with a choice of a **terminal interface** or a **GTK 3 desktop app**. Add and search books, manage members, and track book loans—all backed by simple text files.

> **Choose your interface:** use the console for a minimal setup, or launch the desktop app for forms, searchable tables, and dialogs.

## Get started

Clone the repository:

```bash
git clone https://github.com/kulbir3/LMS.git
cd LMS
```

### Option 1: Terminal

Requires GCC and GNU Make.

```bash
make
make run
```

### Option 2: GTK desktop app

Requires GCC, GNU Make, GTK 3 development files, and `pkg-config`. On Debian or Ubuntu:

```bash
sudo apt install build-essential pkg-config libgtk-3-dev
make ui
make run-ui
```

## What you can do

| Area | Actions |
| --- | --- |
| **Books** | Add books, browse the catalogue, and search by title or genre |
| **Users** | Add members, search user records, and remove selected users |
| **Loans** | Issue and return books; available copy counts update automatically |
| **Validation** | Check IDs, names, email addresses, phone numbers, genres, and copy counts |
| **Activity** | Keep current loans and issue/return history in log files |

The desktop app groups these actions into **Books**, **Users**, and **Issue / Return** tabs. The console app offers the same core workflows through a numbered menu. Both interfaces use the same data files, so changes are available whichever interface you launch next.

## Validation rules

- Book and user IDs must contain digits only.
- Names and author names must start with a letter and contain letters and spaces.
- Genres must start with a letter and contain letters, spaces, and hyphens.
- Email addresses must match the application's basic email format.
- Phone numbers must contain 10 digits and start with `9`.
- Book copy counts must be whole numbers from `1` to `100,000`.
- Duplicate book IDs, user IDs, email addresses, and phone numbers are rejected.

## Data and files

Records are stored in the repository directory:

| File | Contents |
| --- | --- |
| `Book.txt` | Book catalogue and available copy counts |
| `user.txt` | User records |
| `issue_log.txt` | Books currently on loan |
| `history_log.txt` | Issue and return activity |

Keep these files alongside the executable when running the application. Back them up before making manual edits.

## Useful commands

| Command | Purpose |
| --- | --- |
| `make` | Build the console app (`lms`) |
| `make run` | Build, then launch the console app |
| `make ui` | Build the GTK app (`lms-ui`) |
| `make run-ui` | Build, then launch the GTK app |
| `make clean` | Remove generated executables |

## Project layout

```text
├── library_M_S.c      # Console menu
├── gtk_lms.c          # GTK desktop interface
├── ui.c               # Console UI and input helpers
├── myfunctions.h      # Shared structures and declarations
├── Makefile           # Build and run targets
├── add_book.c
├── add_user.c
├── issue.c
├── Return_book.c
├── search_book.c
├── Search_user.c
├── remove_user.c
├── display_info.c
├── user_exist.c
├── regex.c            # Input validation
├── time.c             # Timestamp helper
└── exit.c
```

## Documentation

- [User Guide](docs/user-guide.md) — setup, everyday workflows, and validation rules.
- [Developer Guide](docs/developer-guide.md) — architecture, build targets, and text-file formats.

## Contributing

Build the relevant interface with the commands above before submitting changes. See the [Developer Guide](docs/developer-guide.md) for implementation notes.

## Author

Kulbir
