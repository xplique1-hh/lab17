#ifndef ARRAYS_H
#define ARRAYS_H

#define MAX_LEN 100

int fill_strings(char **arr, int n);
char **copy_until_stop(char **arr, int n, int *new_size);
void free_strings(char **arr, int n);

#endif
