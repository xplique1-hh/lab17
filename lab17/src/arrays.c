#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arrays.h"
int fill_strings(char **arr, int n)
{
    char word[MAX_LEN];

    for (int i = 0; i < n; i++) {
        if (scanf("%99s", word) != 1)
            return 0;

        arr[i] = malloc(strlen(word) + 1);
        if (arr[i] == NULL)
            return 0;

        strcpy(arr[i], word);
    }
    return 1;
}
char **copy_until_stop(char **arr, int n, int *new_size)
{
    char **result = NULL;
    int size = 0;

    *new_size = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i], "STOP") == 0)
            break;

        char **temp = realloc(result, (size + 1) * sizeof(char *));
        if (temp == NULL) {
            printf("Не удалось выделить память\n");
            free_strings(result, size);
            return NULL;
        }
        result = temp;

        result[size] = malloc(strlen(arr[i]) + 1);
        if (result[size] == NULL) {
            printf("Не удалось выделить память\n");
            free_strings(result, size);
            return NULL;
        }
        strcpy(result[size], arr[i]);
        size++;
    }

    *new_size = size;
    return result;
}
void free_strings(char **arr, int n)
{
    for (int i = 0; i < n; i++)
        free(arr[i]);
    free(arr);
}
