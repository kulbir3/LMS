CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic
TARGET := lms
SOURCES := library_M_S.c add_book.c add_user.c issue.c Return_book.c \
	search_book.c Search_user.c remove_user.c display_info.c \
	user_exist.c regex.c time.c exit.c ui.c
GTK_TARGET := lms-ui
GTK_SOURCES := gtk_lms.c regex.c time.c
GTK_CFLAGS := $(shell pkg-config --cflags gtk+-3.0)
GTK_LIBS := $(shell pkg-config --libs gtk+-3.0)

.PHONY: all clean run ui run-ui

all: $(TARGET)

$(TARGET): $(SOURCES) myfunctions.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

$(GTK_TARGET): $(GTK_SOURCES)
	$(CC) $(CFLAGS) $(GTK_CFLAGS) $(GTK_SOURCES) -o $(GTK_TARGET) $(GTK_LIBS)

ui: $(GTK_TARGET)

run-ui: $(GTK_TARGET)
	./$(GTK_TARGET)

clean:
	rm -f $(TARGET) $(GTK_TARGET)
