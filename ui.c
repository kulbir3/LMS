#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "myfunctions.h"

int read_line(char *buffer, size_t size) {
    if (buffer == NULL || size < 2)
        return 0;

    if (fgets(buffer, (int)size, stdin) == NULL)
        return feof(stdin) ? -1 : 0;

    buffer[strcspn(buffer, "\r\n")] = '\0';
    if (buffer[0] == '\0')
        return 0;
    return 1;
}

int read_int(const char *prompt, int *value) {
    char input[64];
    char *end;
    long parsed;

    printf("%s: ", prompt);
    int line_result = read_line(input, sizeof(input));
    if (line_result < 0) {
        *value = -1;
        return 0;
    }
    if (line_result == 0)
        return 0;

    parsed = strtol(input, &end, 10);
    if (*end != '\0')
        return 0;
    *value = (int)parsed;
    return 1;
}

void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void print_header(const char *title) {
    clear_screen();
    printf("\n+========================================+\n");
    printf("| %-38s |\n", title);
    printf("+========================================+\n");
}

void print_success(const char *message) {
    printf("\n[SUCCESS] %s\n", message);
}

void print_error(const char *message) {
    printf("\n[ERROR] %s\n", message);
}

void pause_screen(void) {
    char input[4];
    printf("\nPress Enter to continue...");
    if (fgets(input, sizeof(input), stdin) == NULL)
        return;
}
