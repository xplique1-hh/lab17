# Домашнее задание: динамические массивы

## Условие задачи
Дан массив строк (Вариант 26). Копировать их в новый динамический массив `char**` через `realloc` с самого начала до тех пор, пока не встретится строка `"STOP"`.

**Обязательные требования:**
*   безопасный вызов `realloc` через временный указатель с проверкой на `NULL`;
*   освобождение всей динамической памяти (`free`);
*   если подходящих элементов нет, функция возвращает `NULL` и размер `0`.

## 1. Алгоритм и блок-схема

### Алгоритм
1. **Начало**
2. Включить русскую локаль (`setlocale`).
3. Ввести количество строк `n`. Если ввод некорректен или `n <= 0`, завершить программу.
4. Выделить память под массив `arr` из `n` указателей (`calloc`) и проверить на `NULL`.
5. Вызвать функцию `fill_strings` для ввода `n` строк.
6. Вызвать функцию `copy_until_stop`:
   - установить `result = NULL`, `size = 0`;
   - перебирать строки, пока они не закончились и не встретилась `"STOP"`;
   - увеличить массив на один элемент через `realloc` с временным указателем `temp`;
   - выделить память под строку и скопировать её;
   - вернуть новый массив и его размер.
7. Если массив равен `NULL`, вывести сообщение, что он пуст. Иначе вывести его элементы.
8. Освободить память обоих массивов функцией `free_strings`.
9. **Конец**

### Блок-схема

**Основная программа**

<img width="1442" height="3372" alt="blok_shema_main" src="https://github.com/user-attachments/assets/b956e96b-1bf9-4258-9723-ed6d3f91fcc9" />


**Функция `copy_until_stop`**

<img width="1400" height="2960" alt="blok_shema_copy_until_stop (1)" src="https://github.com/user-attachments/assets/5aaac19f-f313-4e10-b35a-ba06ca42a3aa" />


## 2. Реализация программы

### Реализованные функции

```
1. int fill_strings(char **arr, int n)
   Назначение: заполнение массива строками
   Параметры:
   arr - указатель на массив
   n - размер массива
   Возвращает: 1 при успехе, 0 при ошибке

2. char **copy_until_stop(char **arr, int n, int *new_size)
   Назначение: копирование строк до "STOP" в новый массив
   Параметры:
   arr - исходный массив
   n - его размер
   new_size - сюда записывается размер нового массива
   Возвращает: новый массив или NULL (размер 0)

3. void free_strings(char **arr, int n)
   Назначение: освобождение строк и массива
   Параметры:
   arr - указатель на массив
   n - размер массива
```

### src/arrays.h

```c
#ifndef ARRAYS_H
#define ARRAYS_H

#define MAX_LEN 100

int fill_strings(char **arr, int n);
char **copy_until_stop(char **arr, int n, int *new_size);
void free_strings(char **arr, int n);

#endif
```

### src/arrays.c

```c
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arrays.h"

/* Ввод n строк. Возвращает 1 при успехе, 0 при ошибке */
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

/* Копирует строки в новый массив, пока не встретится STOP */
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

/* Освобождает каждую строку, потом сам массив */
void free_strings(char **arr, int n)
{
    for (int i = 0; i < n; i++)
        free(arr[i]);
    free(arr);
}
```

### src/main.c

```c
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
```

## 3. Результаты работы программы

```
Количество строк: 4
Введите строки:
apple
banana
STOP
cherry
Новый массив, размер 2:
apple
banana
```

Если `STOP` введено первым:

```
Количество строк: 1
Введите строки:
STOP
Массив пуст (NULL), размер 0
```

## 4. Информация о разработчике

Сергеенков Дмитрий бИЦТ-261
