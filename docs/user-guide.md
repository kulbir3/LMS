# User Guide

This guide covers the console and GTK desktop interfaces. Both interfaces use the text files in the repository as their data store. Start the application from the repository directory so it can find those files.

## Launch the application

### Console

Build and start the terminal menu:

```bash
make run
```

Enter a menu number, provide the requested values, then press Enter when prompted to continue. Choose **9** to exit.

### GTK desktop

Install GTK 3 development packages if needed, then build and start the desktop app:

```bash
sudo apt install build-essential pkg-config libgtk-3-dev
make run-ui
```

The window contains **Books**, **Users**, and **Issue / Return** tabs. Errors and successful actions appear in dialogs.

## Manage books

1. Open the **Books** tab in the desktop app, or select **Add book** in the console.
2. Enter a numeric ID, book name, author, genre, and a copy count.
3. Submit the form or complete the prompts. The catalogue refreshes after a successful addition.
4. Search the catalogue by entering a title or genre in the search field. The console search accepts a title or genre query.

The book list shows each book's ID, title, author, genre, and currently available copies.

## Manage users

1. Open the **Users** tab or select **Add user** in the console.
2. Enter a numeric ID, name, email address, and phone number.
3. To find a user, search by ID, name, or email in the desktop app. In the console, choose **Search user** and enter the user's ID.
4. To remove someone in the desktop app, select their row and choose **Remove Selected**, then confirm. In the console, choose **Remove user** and enter the ID.

Duplicate IDs, email addresses, and phone numbers are rejected.

## Issue and return books

### Issue a book

1. Open **Issue / Return**, or choose **Issue book** in the console.
2. Enter the ID of an existing user and the ID of the book.
3. The application records the loan and reduces the available copy count by one.
4. Check the current-loans table in the desktop app, or `issue_log.txt`, to see active loans.

An issue is rejected if the user does not exist, the book does not exist, or there are no available copies.

### Return a book

1. In **Issue / Return**, enter the book ID and user ID in the return form; in the console, choose **Return book** and enter both IDs when prompted.
2. The application finds the matching active loan, removes it from the current-loans list, and increases the available copy count.

The return is rejected if there is no active loan matching both IDs.

## Validation

- IDs must contain digits only.
- Names and author names must start with a letter and contain only letters and spaces.
- Genres must start with a letter and contain letters, spaces, and hyphens; the minimum length is three characters.
- Emails follow the application's basic pattern: alphanumeric local part, alphabetic domain, and a 2-or-more-letter suffix (for example, `reader@example.com`).
- Phone numbers must contain exactly 10 digits and start with `9`.
- Copy counts must be whole numbers from 1 through 100,000.

## Data files

Data is saved in the repository directory:

| File | Purpose |
| --- | --- |
| `Book.txt` | Catalogue and available copy counts |
| `user.txt` | User records |
| `issue_log.txt` | Active loans |
| `history_log.txt` | Issue and return activity |

Both interfaces read and update these same files. Back them up before editing them manually.
