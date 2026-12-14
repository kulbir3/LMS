# Library Management System

A console-based Library Management System written in C. It provides a menu-driven terminal interface for managing books and users, issuing and returning books, searching records, and viewing activity logs. Data is stored in plain text files.

## Features

- Polished terminal menu with clear success and error messages
- Add books with ID, name, author, genre, and copy count
- Add users with ID, name, email, and phone number
- Display all books or users
- Search books by name or genre
- Search users by ID
- Remove users
- Issue and return books with automatic copy-count updates
- Prevent duplicate book IDs, user IDs, emails, and phone numbers
- Validate names, IDs, emails, phone numbers, genres, and copy counts
- Record issue and return activity in `issue_log.txt` and `history_log.txt`

## Tech Stack

- **Language:** C
- **Storage:** plain text files (`Book.txt`, `user.txt`) with no database
- **Validation:** POSIX regex (`<regex.h>`) and C input checks
- **Build:** GNU Make and GCC
- **Desktop UI:** GTK 3

## Requirements

- GCC
- GNU Make
- A POSIX-compatible terminal
- GTK 3 development packages for the desktop UI

## Project Structure

```
.
├── library_M_S.c      # main function and menu loop
├── myfunctions.h      # structures and shared declarations
├── ui.c               # terminal layout and input helpers
├── gtk_lms.c          # GTK 3 desktop interface
├── Makefile           # build and run commands
├── add_book.c
├── add_user.c
├── issue.c
├── Return_book.c
├── search_book.c
├── Search_user.c
├── remove_user.c
├── display_info.c
├── user_exist.c
├── regex.c             # input validation helpers
├── time.c              # timestamp helper
├── exit.c
├── Book.txt            # book records
├── user.txt             # user records
├── issue_log.txt        # log of currently issued books
└── history_log.txt      # full issue history with timestamps
```

## Getting the Code

```bash
git clone git@github.com:kulbir3/LMS2.git
cd LMS2
```

To update an existing clone:

```bash
git fetch origin
git pull origin main
```

## Building

Use the included Makefile:

```bash
make
```

Build the GTK desktop interface:

```bash
make ui
```

To build and run in one step:

```bash
make run
```

To launch the desktop interface:

```bash
make run-ui
```

## Running

```bash
make run
```

The program displays a numbered menu:

```
+========================================+
| Library Management System              |
+========================================+
  1. Add book
  2. Add user
  3. Display information
  4. Issue book
  5. Return book
  6. Search book
  7. Remove user
  8. Search user
  9. Exit
```

Enter a number from `1` to `9` and follow the prompts. Records persist between runs in `Book.txt` and `user.txt`.

To remove the compiled executable:

```bash
make clean
```

## Validation Rules

- Book IDs and user IDs must be numeric.
- Names and authors must start with a letter and contain only letters and spaces.
- Genres must start with a letter and contain letters, spaces, and hyphens.
- Emails must match a basic `name@example.com` pattern.
- Phone numbers must be 10 digits starting with 9.
- Book copy counts must be whole numbers greater than zero.
- Duplicate IDs, emails, and phone numbers are rejected.

## Author

Kulbir
