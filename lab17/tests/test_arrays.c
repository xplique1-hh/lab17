#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "arrays.h"

int main(void)
{
    char *words[] = {"apple", "banana", "STOP", "cherry"};
    int size;

    char **result = copy_until_stop(words, 4, &size);
    assert(size == 2);
    assert(strcmp(result[0], "apple") == 0);
    assert(strcmp(result[1], "banana") == 0);
    free_strings(result, size);

    /* STOP стоит первым */
    result = copy_until_stop(words + 2, 2, &size);
    assert(result == NULL && size == 0);

    /* STOP нет: копируется всё */
    result = copy_until_stop(words, 2, &size);
    assert(size == 2);
    free_strings(result, size);

    printf("Тесты пройдены\n");
    return 0;
}
