#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

int main() {
    FILE *in;
    FILE *out;
    char filename[512];
    char line[256];
    int start_of_line = 1;
    int error = 0;

    printf("Введите имя нового файла: ");
    if (fgets(filename, sizeof filename, stdin) == NULL) {
        return 1;
    }
    filename[strcspn(filename, "\r\n")] = '\0';

    in = fopen("winter.txt", "r");
    if (in == NULL) {
        printf("Не удалось открыть winter.txt.\n");
        return 1;
    }

    out = fopen(filename, "wx");
    if (out == NULL) {
        printf("Не удалось создать новый файл.\n");
        fclose(in);
        return 1;
    }

    while (fgets(line, sizeof line, in) != NULL) {
        if ((start_of_line && fputc('!', out) == EOF) ||
            fputs(line, out) == EOF) {
            error = 1;
            break;
        }
        start_of_line = strchr(line, '\n') != NULL;
    }

    if (ferror(in)) {
        error = 1;
    }
    fclose(in);
    if (fclose(out) == EOF || error) {
        printf("Ошибка чтения текста или записи результата.\n");
        return 1;
    }

    printf("Результат записан в %s.\n", filename);
    return 0;
}
