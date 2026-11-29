#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    FILE *in;
    char token[128];
    char *end;
    double number;
    double sum = 0;
    unsigned long long count = 0;
    int error;

    in = fopen("temp.txt", "r");
    if (in == NULL) {
        printf("Не удалось открыть temp.txt.\n");
        return 1;
    }

    while (fscanf(in, "%127s", token) == 1) {
        number = strtod(token, &end);
        if (end == token || *end != '\0' || !isfinite(number)) {
            printf("Некорректное число в temp.txt: %s\n", token);
            fclose(in);
            return 1;
        }

        if (trunc(number) == number) {
            sum += number;
            count++;
        }
    }

    error = ferror(in);
    fclose(in);

    if (error) {
        printf("Ошибка чтения temp.txt.\n");
        return 1;
    }
    if (count == 0) {
        printf("В temp.txt нет целых чисел.\n");
        return 0;
    }

    printf("Среднее арифметическое = %.10g\n", sum / count);
    return 0;
}
