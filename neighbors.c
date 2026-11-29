#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

int read_number(FILE *in, double *number) {
    char line[256];
    char *end;
    char *comma;

    if (fgets(line, sizeof line, in) == NULL) {
        return ferror(in) ? -1 : 0;
    }
    if (strchr(line, '\n') == NULL && !feof(in)) {
        return -1;
    }

    comma = strchr(line, ',');
    if (comma != NULL && strchr(line, '.') == NULL) {
        *comma = '.';
    }

    *number = strtod(line, &end);
    if (end == line || !isfinite(*number)) {
        return -1;
    }

    while (isspace((unsigned char)*end)) {
        end++;
    }
    return *end == '\0' ? 1 : -1;
}

int main() {
    char filename[512];
    char result[528];
    const char *extension = NULL;
    const char *i;
    FILE *in;
    FILE *out;
    double previous;
    double current;
    double average;
    int status = 1;
    int error = 0;

    printf("Введите имя исходного файла: ");
    if (fgets(filename, sizeof filename, stdin) == NULL) {
        return 1;
    }
    filename[strcspn(filename, "\r\n")] = '\0';

    for (i = filename; *i != '\0'; i++) {
        if (*i == '/' || *i == '\\') {
            extension = NULL;
        } else if (*i == '.') {
            extension = i;
        }
    }
    if (extension == NULL) {
        extension = i;
    }

    snprintf(result, sizeof result, "%.*s_average6%s",
        (int)(extension - filename), filename, extension);

    in = fopen(filename, "r");
    if (in == NULL) {
        printf("Не удалось открыть исходный файл.\n");
        return 1;
    }
    if (read_number(in, &previous) != 1 ||
        read_number(in, &current) != 1) {
        printf("В начале файла нужны два корректных числа.\n");
        fclose(in);
        return 1;
    }

    out = fopen(result, "w");
    if (out == NULL) {
        printf("Не удалось открыть файл результата.\n");
        fclose(in);
        return 1;
    }

    do {
        average = previous / 2.0 + current / 2.0;
        if (fprintf(out, "%.17g\n", average) < 0) {
            error = 1;
            break;
        }
        previous = current;
        status = read_number(in, &current);
    } while (status == 1);

    fclose(in);
    if (fclose(out) == EOF || error || status < 0) {
        printf("Ошибка чтения чисел или записи результата.\n");
        return 1;
    }

    printf("Результат записан в %s.\n", result);
    return 0;
}
