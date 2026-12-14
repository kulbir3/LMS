#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "myfunctions.h"

typedef struct {
    GtkWidget *window;
    GtkListStore *book_store;
    GtkListStore *user_store;
    GtkListStore *log_store;
    GtkEntry *book_id;
    GtkEntry *book_name;
    GtkEntry *book_author;
    GtkEntry *book_genre;
    GtkEntry *book_copies;
    GtkEntry *book_search;
    GtkEntry *user_id;
    GtkEntry *user_name;
    GtkEntry *user_email;
    GtkEntry *user_number;
    GtkEntry *user_search;
    GtkEntry *issue_user_id;
    GtkEntry *issue_book_id;
    GtkEntry *return_book_id;
    GtkEntry *return_user_id;
} App;

static void show_message(App *app, GtkMessageType type, const char *title,
                         const char *text) {
    GtkWidget *dialog = gtk_message_dialog_new(
        GTK_WINDOW(app->window), GTK_DIALOG_MODAL,
        type, GTK_BUTTONS_OK, "%s", text);
    gtk_window_set_title(GTK_WINDOW(dialog), title);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

static GtkWidget *create_book_view(GtkListStore *store) {
    GtkWidget *view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));
    gtk_tree_view_set_enable_search(GTK_TREE_VIEW(view), TRUE);

    const char *titles[] = {"ID", "Name", "Author", "Genre", "Copies"};
    for (int i = 0; i < 5; i++) {
        GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
        GtkTreeViewColumn *column = gtk_tree_view_column_new_with_attributes(
            titles[i], renderer, "text", i, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(view), column);
        gtk_tree_view_column_set_resizable(column, TRUE);
        gtk_tree_view_column_set_expand(column, i == 1 || i == 2);
    }
    return view;
}

static GtkWidget *create_user_view(GtkListStore *store) {
    GtkWidget *view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));
    gtk_tree_view_set_enable_search(GTK_TREE_VIEW(view), TRUE);

    const char *titles[] = {"ID", "Name", "Email", "Phone"};
    for (int i = 0; i < 4; i++) {
        GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
        GtkTreeViewColumn *column = gtk_tree_view_column_new_with_attributes(
            titles[i], renderer, "text", i, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(view), column);
        gtk_tree_view_column_set_resizable(column, TRUE);
        gtk_tree_view_column_set_expand(column, i > 0);
    }
    return view;
}

static void refresh_books(App *app) {
    FILE *file = fopen("Book.txt", "r");
    char line[512];
    gtk_list_store_clear(app->book_store);
    if (!file)
        return;

    while (fgets(line, sizeof(line), file)) {
        char id[20], name[30], author[20], genre[100];
        int copies;
        if (sscanf(line, "Id:%[^|]|Name:%[^|]|Author:%[^|]|Genre:%[^|]|Copies:%d",
                   id, name, author, genre, &copies) == 5) {
            GtkTreeIter iter;
            gtk_list_store_append(app->book_store, &iter);
            gtk_list_store_set(app->book_store, &iter,
                               0, id, 1, name, 2, author, 3, genre,
                               4, copies, -1);
        }
    }
    fclose(file);
}

static void refresh_users(App *app) {
    FILE *file = fopen("user.txt", "r");
    char line[512];
    gtk_list_store_clear(app->user_store);
    if (!file)
        return;

    while (fgets(line, sizeof(line), file)) {
        char id[20], name[30], email[50], number[30];
        if (sscanf(line, "Id:%[^|]|Name:%[^|]|Email:%[^|]|Number:%29s",
                   id, name, email, number) == 4) {
            GtkTreeIter iter;
            gtk_list_store_append(app->user_store, &iter);
            gtk_list_store_set(app->user_store, &iter,
                               0, id, 1, name, 2, email, 3, number, -1);
        }
    }
    fclose(file);
}

static void refresh_logs(App *app) {
    FILE *file = fopen("issue_log.txt", "r");
    char line[512];
    gtk_list_store_clear(app->log_store);
    if (!file)
        return;

    while (fgets(line, sizeof(line), file)) {
        char id[20], name[30], author[20], genre[100], user_id[20];
        if (sscanf(line, "Id:%[^|]|Name:%[^|]|Author:%[^|]|Genre:%[^|]|UId:%19s",
                   id, name, author, genre, user_id) == 5) {
            GtkTreeIter iter;
            gtk_list_store_append(app->log_store, &iter);
            gtk_list_store_set(app->log_store, &iter,
                               0, id, 1, name, 2, user_id, -1);
        }
    }
    fclose(file);
}

static gboolean record_exists(const char *file_name, const char *value) {
    FILE *file = fopen(file_name, "r");
    char line[512];
    if (!file)
        return FALSE;

    while (fgets(line, sizeof(line), file)) {
        char id[20];
        if (sscanf(line, "Id:%19[^|]|", id) == 1 &&
            strcmp(id, value) == 0) {
            fclose(file);
            return TRUE;
        }
    }
    fclose(file);
    return FALSE;
}

static void on_add_book(GtkButton *button, gpointer data) {
    App *app = data;
    const char *id = gtk_entry_get_text(app->book_id);
    const char *name = gtk_entry_get_text(app->book_name);
    const char *author = gtk_entry_get_text(app->book_author);
    const char *genre = gtk_entry_get_text(app->book_genre);
    const char *copies_text = gtk_entry_get_text(app->book_copies);
    char *end;
    long copies;

    if (!valid_id(id)) {
        show_message(app, GTK_MESSAGE_ERROR, "Validation", "Book ID must contain digits only.");
        return;
    }
    if (record_exists("Book.txt", id)) {
        show_message(app, GTK_MESSAGE_ERROR, "Duplicate", "A book with this ID already exists.");
        return;
    }
    if (!valid_name(name)) {
        show_message(app, GTK_MESSAGE_ERROR, "Validation",
                     "Book name must start with a letter and contain only letters and spaces.");
        return;
    }
    if (!valid_name(author)) {
        show_message(app, GTK_MESSAGE_ERROR, "Validation",
                     "Author name must start with a letter and contain only letters and spaces.");
        return;
    }
    if (!valid_genre(genre)) {
        show_message(app, GTK_MESSAGE_ERROR, "Validation",
                     "Genre must start with a letter and contain letters, spaces, and hyphens.");
        return;
    }
    copies = strtol(copies_text, &end, 10);
    if (*end != '\0' || copies < 1 || copies > 100000) {
        show_message(app, GTK_MESSAGE_ERROR, "Validation",
                     "Copies must be a whole number greater than zero.");
        return;
    }

    FILE *file = fopen("Book.txt", "a");
    if (!file) {
        show_message(app, GTK_MESSAGE_ERROR, "File Error", "Could not open Book.txt.");
        return;
    }
    fprintf(file, "Id:%s|Name:%s|Author:%s|Genre:%s|Copies:%ld\n",
            id, name, author, genre, copies);
    fclose(file);
    gtk_entry_set_text(app->book_id, "");
    gtk_entry_set_text(app->book_name, "");
    gtk_entry_set_text(app->book_author, "");
    gtk_entry_set_text(app->book_genre, "");
    gtk_entry_set_text(app->book_copies, "");
    refresh_books(app);
    show_message(app, GTK_MESSAGE_INFO, "Success", "Book added successfully.");
}

static gboolean value_exists(const char *file_name, int field,
                             const char *value) {
    FILE *file = fopen(file_name, "r");
    char line[512];
    if (!file)
        return FALSE;
    while (fgets(line, sizeof(line), file)) {
        char id[20], name[30], email[50];
        long long number;
        if (sscanf(line, "Id:%[^|]|Name:%[^|]|Email:%[^|]|Number:%lld",
                   id, name, email, &number) == 4) {
            if ((field == 0 && strcmp(id, value) == 0) ||
                (field == 1 && strcmp(email, value) == 0) ||
                (field == 2 && number == atoll(value))) {
                fclose(file);
                return TRUE;
            }
        }
    }
    fclose(file);
    return FALSE;
}

static void on_add_user(GtkButton *button, gpointer data) {
    App *app = data;
    const char *id = gtk_entry_get_text(app->user_id);
    const char *name = gtk_entry_get_text(app->user_name);
    const char *email = gtk_entry_get_text(app->user_email);
    const char *number = gtk_entry_get_text(app->user_number);

    if (!valid_id(id)) {
        show_message(app, GTK_MESSAGE_ERROR, "Validation", "User ID must contain digits only.");
        return;
    }
    if (value_exists("user.txt", 0, id)) {
        show_message(app, GTK_MESSAGE_ERROR, "Duplicate", "A user with this ID already exists.");
        return;
    }
    if (!valid_name(name)) {
        show_message(app, GTK_MESSAGE_ERROR, "Validation",
                     "Name must start with a letter and contain only letters and spaces.");
        return;
    }
    if (!valid_email(email)) {
        show_message(app, GTK_MESSAGE_ERROR, "Validation",
                     "Enter a valid email, for example name@example.com.");
        return;
    }
    if (value_exists("user.txt", 1, email)) {
        show_message(app, GTK_MESSAGE_ERROR, "Duplicate", "This email is already registered.");
        return;
    }
    if (!valid_num(number)) {
        show_message(app, GTK_MESSAGE_ERROR, "Validation",
                     "Phone number must be 10 digits and start with 9.");
        return;
    }
    if (value_exists("user.txt", 2, number)) {
        show_message(app, GTK_MESSAGE_ERROR, "Duplicate", "This phone number is already registered.");
        return;
    }

    FILE *file = fopen("user.txt", "a");
    if (!file) {
        show_message(app, GTK_MESSAGE_ERROR, "File Error", "Could not open user.txt.");
        return;
    }
    fprintf(file, "Id:%s|Name:%s|Email:%s|Number:%s\n", id, name, email, number);
    fclose(file);
    gtk_entry_set_text(app->user_id, "");
    gtk_entry_set_text(app->user_name, "");
    gtk_entry_set_text(app->user_email, "");
    gtk_entry_set_text(app->user_number, "");
    refresh_users(app);
    show_message(app, GTK_MESSAGE_INFO, "Success", "User added successfully.");
}

static gboolean desktop_user_exists(const char *id) {
    FILE *file = fopen("user.txt", "r");
    char line[512];
    if (!file)
        return FALSE;
    while (fgets(line, sizeof(line), file)) {
        char existing_id[20], name[30], email[50];
        long long number;
        if (sscanf(line, "Id:%[^|]|Name:%[^|]|Email:%[^|]|Number:%lld",
                   existing_id, name, email, &number) == 4 &&
            strcmp(existing_id, id) == 0) {
            fclose(file);
            return TRUE;
        }
    }
    fclose(file);
    return FALSE;
}

static void on_issue(GtkButton *button, gpointer data) {
    App *app = data;
    const char *user_id = gtk_entry_get_text(app->issue_user_id);
    const char *book_id = gtk_entry_get_text(app->issue_book_id);
    if (!valid_id(user_id) || !desktop_user_exists(user_id)) {
        show_message(app, GTK_MESSAGE_ERROR, "Validation", "Enter a valid existing user ID.");
        return;
    }
    if (!valid_id(book_id)) {
        show_message(app, GTK_MESSAGE_ERROR, "Validation", "Enter a valid numeric book ID.");
        return;
    }

    FILE *source = fopen("Book.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    FILE *issue_log = fopen("issue_log.txt", "a");
    char line[512];
    gboolean found = FALSE;
    if (!source || !temp || !issue_log) {
        show_message(app, GTK_MESSAGE_ERROR, "File Error", "Could not open library files.");
        if (source) fclose(source);
        if (temp) fclose(temp);
        if (issue_log) fclose(issue_log);
        return;
    }

    while (fgets(line, sizeof(line), source)) {
        char id[20], name[30], author[20], genre[100];
        int copies;
        if (sscanf(line, "Id:%[^|]|Name:%[^|]|Author:%[^|]|Genre:%[^|]|Copies:%d",
                   id, name, author, genre, &copies) == 5) {
            if (strcmp(id, book_id) == 0 && copies > 0) {
                found = TRUE;
                copies--;
                fprintf(issue_log, "Id:%s|Name:%s|Author:%s|Genre:%s|UId:%s\n",
                        id, name, author, genre, user_id);
                char time_text[50];
                get_time(time_text, sizeof(time_text));
                FILE *history = fopen("history_log.txt", "a");
                if (history) {
                    fprintf(history, "User id: %s Book: %s Issued time: %s\n",
                            user_id, name, time_text);
                    fclose(history);
                }
            }
            fprintf(temp, "Id:%s|Name:%s|Author:%s|Genre:%s|Copies:%d\n",
                    id, name, author, genre, copies);
        }
    }
    fclose(source);
    fclose(temp);
    fclose(issue_log);
    remove("Book.txt");
    rename("temp.txt", "Book.txt");

    refresh_books(app);
    refresh_logs(app);
    if (found)
        show_message(app, GTK_MESSAGE_INFO, "Success", "Book issued successfully.");
    else
        show_message(app, GTK_MESSAGE_ERROR, "Unavailable",
                     "Book was not found or has no copies available.");
}

static void on_return(GtkButton *button, gpointer data) {
    App *app = data;
    const char *book_id = gtk_entry_get_text(app->return_book_id);
    const char *user_id = gtk_entry_get_text(app->return_user_id);
    if (!valid_id(book_id) || !valid_id(user_id)) {
        show_message(app, GTK_MESSAGE_ERROR, "Validation",
                     "Enter valid numeric book and user IDs.");
        return;
    }

    FILE *issues = fopen("issue_log.txt", "r");
    FILE *issue_temp = fopen("temp_issue.txt", "w");
    char line[512];
    gboolean found = FALSE;
    char book_name[30] = "";
    if (!issues || !issue_temp) {
        show_message(app, GTK_MESSAGE_ERROR, "File Error", "Could not open issue log.");
        if (issues) fclose(issues);
        if (issue_temp) fclose(issue_temp);
        return;
    }

    while (fgets(line, sizeof(line), issues)) {
        char id[20], name[30], author[20], genre[100], uid[20];
        if (sscanf(line, "Id:%[^|]|Name:%[^|]|Author:%[^|]|Genre:%[^|]|UId:%19s",
                   id, name, author, genre, uid) == 5) {
            if (strcmp(id, book_id) == 0 && strcmp(uid, user_id) == 0) {
                found = TRUE;
                strcpy(book_name, name);
            } else {
                fprintf(issue_temp, "Id:%s|Name:%s|Author:%s|Genre:%s|UId:%s\n",
                        id, name, author, genre, uid);
            }
        }
    }
    fclose(issues);
    fclose(issue_temp);

    if (!found) {
        remove("temp_issue.txt");
        show_message(app, GTK_MESSAGE_ERROR, "Not Found",
                     "No matching issued book record was found.");
        return;
    }

    FILE *books = fopen("Book.txt", "r");
    FILE *book_temp = fopen("temp_book.txt", "w");
    if (!books || !book_temp) {
        show_message(app, GTK_MESSAGE_ERROR, "File Error", "Could not open book records.");
        if (books) fclose(books);
        if (book_temp) fclose(book_temp);
        return;
    }
    while (fgets(line, sizeof(line), books)) {
        char id[20], name[30], author[20], genre[100];
        int copies;
        if (sscanf(line, "Id:%[^|]|Name:%[^|]|Author:%[^|]|Genre:%[^|]|Copies:%d",
                   id, name, author, genre, &copies) == 5) {
            if (strcmp(id, book_id) == 0)
                copies++;
            fprintf(book_temp, "Id:%s|Name:%s|Author:%s|Genre:%s|Copies:%d\n",
                    id, name, author, genre, copies);
        }
    }
    fclose(books);
    fclose(book_temp);
    remove("issue_log.txt");
    rename("temp_issue.txt", "issue_log.txt");
    remove("Book.txt");
    rename("temp_book.txt", "Book.txt");

    char time_text[50];
    get_time(time_text, sizeof(time_text));
    FILE *history = fopen("history_log.txt", "a");
    if (history) {
        fprintf(history, "User id: %s Book: %s Return time: %s\n",
                user_id, book_name, time_text);
        fclose(history);
    }
    refresh_books(app);
    refresh_logs(app);
    show_message(app, GTK_MESSAGE_INFO, "Success", "Book returned successfully.");
}

static void on_remove_user(GtkButton *button, gpointer data) {
    App *app = data;
    GtkTreeSelection *selection =
        gtk_tree_view_get_selection(GTK_TREE_VIEW(g_object_get_data(G_OBJECT(app->window),
                                                                   "user-view")));
    GtkTreeModel *model;
    GtkTreeIter iter;
    if (!gtk_tree_selection_get_selected(selection, &model, &iter)) {
        show_message(app, GTK_MESSAGE_ERROR, "Selection", "Select a user to remove.");
        return;
    }
    char *id;
    gtk_tree_model_get(model, &iter, 0, &id, -1);

    GtkWidget *dialog = gtk_message_dialog_new(
        GTK_WINDOW(app->window), GTK_DIALOG_MODAL,
        GTK_MESSAGE_WARNING, GTK_BUTTONS_YES_NO,
        "Remove user %s?", id);
    gboolean confirmed = gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_YES;
    gtk_widget_destroy(dialog);
    if (!confirmed) {
        g_free(id);
        return;
    }

    FILE *source = fopen("user.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    char line[512];
    if (!source || !temp) {
        show_message(app, GTK_MESSAGE_ERROR, "File Error", "Could not open user.txt.");
        if (source) fclose(source);
        if (temp) fclose(temp);
        g_free(id);
        return;
    }
    while (fgets(line, sizeof(line), source)) {
        char existing_id[20], name[30], email[50];
        long long number;
        if (sscanf(line, "Id:%[^|]|Name:%[^|]|Email:%[^|]|Number:%lld",
                   existing_id, name, email, &number) == 4 &&
            strcmp(existing_id, id) != 0) {
            fprintf(temp, "Id:%s|Name:%s|Email:%s|Number:%lld\n",
                    existing_id, name, email, number);
        }
    }
    fclose(source);
    fclose(temp);
    remove("user.txt");
    rename("temp.txt", "user.txt");
    g_free(id);
    refresh_users(app);
    show_message(app, GTK_MESSAGE_INFO, "Success", "User removed successfully.");
}

static GtkWidget *add_entry_row(GtkGrid *grid, int row,
                                const char *label, GtkEntry **entry) {
    GtkWidget *text = gtk_entry_new();
    gtk_widget_set_hexpand(text, TRUE);
    gtk_grid_attach(grid, gtk_label_new(label), 0, row, 1, 1);
    gtk_grid_attach(grid, text, 1, row, 1, 1);
    if (entry)
        *entry = GTK_ENTRY(text);
    return text;
}

static void on_search_books(GtkSearchEntry *entry, gpointer data) {
    App *app = data;
    const char *text = gtk_entry_get_text(GTK_ENTRY(entry));
    FILE *file = fopen("Book.txt", "r");
    char line[512];
    gtk_list_store_clear(app->book_store);
    if (!file)
        return;
    while (fgets(line, sizeof(line), file)) {
        char id[20], name[30], author[20], genre[100];
        int copies;
        if (sscanf(line, "Id:%[^|]|Name:%[^|]|Author:%[^|]|Genre:%[^|]|Copies:%d",
                   id, name, author, genre, &copies) == 5 &&
            (text[0] == '\0' || strstr(name, text) || strstr(genre, text))) {
            GtkTreeIter iter;
            gtk_list_store_append(app->book_store, &iter);
            gtk_list_store_set(app->book_store, &iter,
                               0, id, 1, name, 2, author, 3, genre,
                               4, copies, -1);
        }
    }
    fclose(file);
}

static void on_search_users(GtkSearchEntry *entry, gpointer data) {
    App *app = data;
    const char *text = gtk_entry_get_text(GTK_ENTRY(entry));
    FILE *file = fopen("user.txt", "r");
    char line[512];
    gtk_list_store_clear(app->user_store);
    if (!file)
        return;
    while (fgets(line, sizeof(line), file)) {
        char id[20], name[30], email[50], number[30];
        if (sscanf(line, "Id:%[^|]|Name:%[^|]|Email:%[^|]|Number:%29s",
                   id, name, email, number) == 4 &&
            (text[0] == '\0' || strcmp(id, text) == 0 ||
             strstr(name, text) || strstr(email, text))) {
            GtkTreeIter iter;
            gtk_list_store_append(app->user_store, &iter);
            gtk_list_store_set(app->user_store, &iter,
                               0, id, 1, name, 2, email, 3, number, -1);
        }
    }
    fclose(file);
}

static GtkWidget *create_books_tab(App *app) {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_container_set_border_width(GTK_CONTAINER(box), 12);
    GtkWidget *form = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(form), 6);
    gtk_grid_set_column_spacing(GTK_GRID(form), 8);

    add_entry_row(GTK_GRID(form), 0, "Book ID:", &app->book_id);
    add_entry_row(GTK_GRID(form), 1, "Name:", &app->book_name);
    add_entry_row(GTK_GRID(form), 2, "Author:", &app->book_author);
    add_entry_row(GTK_GRID(form), 3, "Genre:", &app->book_genre);
    add_entry_row(GTK_GRID(form), 4, "Copies:", &app->book_copies);

    GtkWidget *add_button = gtk_button_new_with_label("Add Book");
    gtk_widget_set_halign(add_button, GTK_ALIGN_END);
    g_signal_connect(add_button, "clicked", G_CALLBACK(on_add_book), app);
    gtk_grid_attach(GTK_GRID(form), add_button, 1, 5, 1, 1);
    gtk_box_pack_start(GTK_BOX(box), form, FALSE, FALSE, 0);

    GtkWidget *search = gtk_search_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(search), "Search by name or genre");
    g_signal_connect(search, "search-changed", G_CALLBACK(on_search_books), app);
    gtk_box_pack_start(GTK_BOX(box), search, FALSE, FALSE, 0);

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll),
                                   GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_container_add(GTK_CONTAINER(scroll), create_book_view(app->book_store));
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);
    return box;
}

static GtkWidget *create_users_tab(App *app) {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_container_set_border_width(GTK_CONTAINER(box), 12);
    GtkWidget *form = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(form), 6);
    gtk_grid_set_column_spacing(GTK_GRID(form), 8);

    add_entry_row(GTK_GRID(form), 0, "User ID:", &app->user_id);
    add_entry_row(GTK_GRID(form), 1, "Name:", &app->user_name);
    add_entry_row(GTK_GRID(form), 2, "Email:", &app->user_email);
    add_entry_row(GTK_GRID(form), 3, "Phone:", &app->user_number);

    GtkWidget *button_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    gtk_widget_set_halign(button_box, GTK_ALIGN_END);
    GtkWidget *add_button = gtk_button_new_with_label("Add User");
    GtkWidget *remove_button = gtk_button_new_with_label("Remove Selected");
    g_signal_connect(add_button, "clicked", G_CALLBACK(on_add_user), app);
    g_signal_connect(remove_button, "clicked", G_CALLBACK(on_remove_user), app);
    gtk_box_pack_start(GTK_BOX(button_box), add_button, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(button_box), remove_button, FALSE, FALSE, 0);
    gtk_grid_attach(GTK_GRID(form), button_box, 1, 4, 1, 1);
    gtk_box_pack_start(GTK_BOX(box), form, FALSE, FALSE, 0);

    GtkWidget *search = gtk_search_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(search), "Search by ID, name, or email");
    g_signal_connect(search, "search-changed", G_CALLBACK(on_search_users), app);
    gtk_box_pack_start(GTK_BOX(box), search, FALSE, FALSE, 0);

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll),
                                   GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    GtkWidget *view = create_user_view(app->user_store);
    g_object_set_data(G_OBJECT(app->window), "user-view", view);
    gtk_container_add(GTK_CONTAINER(scroll), view);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);
    return box;
}

static GtkWidget *create_issue_tab(App *app) {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_container_set_border_width(GTK_CONTAINER(box), 12);
    GtkWidget *issue_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(issue_grid), 8);
    gtk_grid_set_column_spacing(GTK_GRID(issue_grid), 8);
    add_entry_row(GTK_GRID(issue_grid), 0, "User ID:", &app->issue_user_id);
    add_entry_row(GTK_GRID(issue_grid), 1, "Book ID:", &app->issue_book_id);
    GtkWidget *issue_button = gtk_button_new_with_label("Issue Book");
    g_signal_connect(issue_button, "clicked", G_CALLBACK(on_issue), app);
    gtk_grid_attach(GTK_GRID(issue_grid), issue_button, 1, 2, 1, 1);

    GtkWidget *separator = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    GtkWidget *return_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(return_grid), 8);
    gtk_grid_set_column_spacing(GTK_GRID(return_grid), 8);
    add_entry_row(GTK_GRID(return_grid), 0, "Book ID:", &app->return_book_id);
    add_entry_row(GTK_GRID(return_grid), 1, "User ID:", &app->return_user_id);
    GtkWidget *return_button = gtk_button_new_with_label("Return Book");
    g_signal_connect(return_button, "clicked", G_CALLBACK(on_return), app);
    gtk_grid_attach(GTK_GRID(return_grid), return_button, 1, 2, 1, 1);

    GtkWidget *issued_label = gtk_label_new("Currently issued books");
    gtk_widget_set_halign(issued_label, GTK_ALIGN_START);
    GtkWidget *log_view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(app->log_store));
    const char *titles[] = {"Book ID", "Book Name", "User ID"};
    for (int i = 0; i < 3; i++) {
        GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
        GtkTreeViewColumn *column = gtk_tree_view_column_new_with_attributes(
            titles[i], renderer, "text", i, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(log_view), column);
        gtk_tree_view_column_set_expand(column, i > 0);
    }
    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll),
                                   GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_container_add(GTK_CONTAINER(scroll), log_view);

    gtk_box_pack_start(GTK_BOX(box), gtk_label_new("Issue a Book"), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), issue_grid, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), separator, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), gtk_label_new("Return a Book"), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), return_grid, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), issued_label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);
    return box;
}

static void activate(GtkApplication *application, gpointer data) {
    App *app = g_new0(App, 1);
    app->window = gtk_application_window_new(application);
    gtk_window_set_title(GTK_WINDOW(app->window), "Library Management System");
    gtk_window_set_default_size(GTK_WINDOW(app->window), 1050, 700);
    g_object_set_data_full(G_OBJECT(app->window), "app", app, g_free);

    app->book_store = gtk_list_store_new(5, G_TYPE_STRING, G_TYPE_STRING,
                                         G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT);
    app->user_store = gtk_list_store_new(4, G_TYPE_STRING, G_TYPE_STRING,
                                         G_TYPE_STRING, G_TYPE_STRING);
    app->log_store = gtk_list_store_new(3, G_TYPE_STRING, G_TYPE_STRING,
                                        G_TYPE_STRING);

    GtkWidget *notebook = gtk_notebook_new();
    gtk_container_add(GTK_CONTAINER(app->window), notebook);
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook),
                             create_books_tab(app), gtk_label_new("Books"));
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook),
                             create_users_tab(app), gtk_label_new("Users"));
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook),
                             create_issue_tab(app), gtk_label_new("Issue / Return"));

    refresh_books(app);
    refresh_users(app);
    refresh_logs(app);
    gtk_widget_show_all(app->window);
}

int main(int argc, char **argv) {
    GtkApplication *application =
        gtk_application_new("com.kulbir.librarymanager", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(application, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(application), argc, argv);
    g_object_unref(application);
    return status;
}
