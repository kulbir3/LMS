# LMS2 — Library Management System

A console-based Library Management System written in C. Books and users are stored in plain text files, and the program handles adding, issuing, returning, and searching through a simple menu interface.

## Features

- Add books (id, name, author, genre, copies)
- Add users (id, name, email, phone number)
- Issue and return books, with copy counts updated automatically
- Search books and search users
- Remove users
- Display book/user info
- Input validation for names, emails, phone numbers, IDs, and genres (via regex)
- Logs every issue with a timestamp (`issue_log.txt`, `history_log.txt`)

## Tech Stack

- **Language:** C
- **Storage:** plain text files (`Book.txt`, `user.txt`) — no database
- **Validation:** POSIX regex (`<regex.h>`)

## Project Structure

```
LMS2/
├── library_M_S.c      # main() — menu loop
├── myfunctions.h       # struct definitions + function declarations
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
├── Book.txt             # book records (generated/appended at runtime)
├── user.txt             # user records
├── issue_log.txt        # log of currently issued books
└── history_log.txt      # full issue history with timestamps
```
## Getting code
git clone git@github.com:kulbir3/LMS2.git
cd LMS2

## If you've already cloned it and just want the latest changes:
git fetch origin
git pull origin main

## Building

There's no Makefile yet, so compile all the source files together with gcc, linking the regex library:

```bash
gcc library_M_S.c add_book.c add_user.c issue.c Return_book.c search_book.c Search_user.c remove_user.c display_info.c user_exist.c regex.c time.c exit.c -o lms
```

## Running

```bash
./lms
```

You'll get a menu:

```
<===Library Management System===>
1.Add book
2.Add user
3.Display_info
4.Issue book
5.Return book
6.Search book
7.Remove user
8.Search user
9.Exit
```

Pick a number and follow the prompts. Book and user records persist across runs in `Book.txt` and `user.txt`.

## Notes

- Book IDs and user IDs must be numeric.
- Emails must match a basic `name@domain.tld` pattern.
- Names must start with a letter and contain only letters/spaces.
- Phone numbers must be 10 digits starting with 9.

## Author

Kulbir
