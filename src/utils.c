#include <math.h>
#include "utils.h"
#include <errno.h>
#include <limits.h>

void clear_input_buffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void trim_whitespace(char *str)
{
    char *start = str;
    char *end;

    while (isspace((unsigned char)*start))
        start++;

    if (*start == '\0') {
        str[0] = '\0';
        return;
    }

    end = start + strlen(start) - 1;

    while (end > start && isspace((unsigned char)*end))
        end--;

    *(end + 1) = '\0';
    memmove(str, start, strlen(start) + 1);
}

bool safe_read_string(const char *prompt, char *buffer, size_t size)
{
    printf("%s", prompt);

    if (fgets(buffer, size, stdin) == NULL)
        return false;

    buffer[strcspn(buffer, "\n")] = '\0';
    trim_whitespace(buffer);

    return buffer[0] != '\0';
}

bool safe_read_int(const char *prompt, int *value)
{
    char buffer[128];
    char *end;

    printf("%s", prompt);

    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        return false;

    errno = 0;
    long number = strtol(buffer, &end, 10);

    while (isspace((unsigned char)*end))
        end++;

    if (errno != 0 || end == buffer || *end != '\0' ||
        number < INT_MIN || number > INT_MAX)
        return false;

    *value = (int)number;
    return true;
}

bool safe_read_float(const char *prompt, float *value)
{
    char buffer[128];
    char *end;

    printf("%s", prompt);

    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        return false;

    errno = 0;
    float number = strtof(buffer, &end);

    while (isspace((unsigned char)*end))
        end++;

    if (errno != 0 || end == buffer || *end != '\0' || !isfinite(number))
        return false;

    *value = number;
    return true;
}

void get_current_date(char *dest)
{
    time_t now = time(NULL);
    struct tm *current = localtime(&now);

    if (current != NULL)
        strftime(dest, DATE_STR_LEN, "%d-%m-%Y", current);
    else
        strcpy(dest, "Unknown");
}

void print_banner(const char *title)
{
    printf("\n========================================\n");
    printf("          %s\n", title);
    printf("========================================\n");
}

void pause_console(void)
{
    printf("\nPress Enter to continue...");
    getchar();
}