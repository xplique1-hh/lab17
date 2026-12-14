#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "arrays.h"

int main(void)
{
    setlocale(LC_ALL, "Russian");

    int n;

    printf("Количество строк: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Некорректное количество\n");
        return 1;
    }

    char **arr = calloc(n, sizeof(char *));
    if (arr == NULL) {
        printf("Не удалось выделить память\n");
        return 1;
    }

    printf("Введите строки:\n");
    if (!fill_strings(arr, n)) {
        printf("Ошибка ввода\n");
        free_strings(arr, n);
        return 1;
    }

    int new_size;
    char **result = copy_until_stop(arr, n, &new_size);

    if (result == NULL) {
        printf("Массив пуст (NULL), размер 0\n");
    } else {
        printf("Новый массив, размер %d:\n", new_size);
        for (int i = 0; i < new_size; i++)
            printf("%s\n", result[i]);
    }

    free_strings(result, new_size);
    free_strings(arr, n);

    return 0;
}
