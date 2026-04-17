#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

int get_string_input(char **input_str) {
    size_t len = 0;
    ssize_t read;

    if (*input_str != NULL) {
        free(*input_str);
        *input_str = NULL;
    }

    read = getline(input_str, &len, stdin);
    if (read == -1) {
        return -1;
    }

    if (read > 0 && (*input_str)[read - 1] == '\n') {
        (*input_str)[read - 1] = '\0';
    }
    return 0;
}

int read_input(int *input) {
    char *line = NULL;
    size_t len = 0;
    ssize_t read_len;

    read_len = getline(&line, &len, stdin);
    if (read_len == -1) {
        free(line);
        printf("Program has been stopped\n");
        return -1;
    }

    if (read_len > 0 && line[read_len - 1] == '\n') {
        line[read_len - 1] = '\0';
    }

    char *endptr;
    long val = strtol(line, &endptr, 10);

    if (*endptr != '\0' || line[0] == '\0') {
        printf("You can't input such symbols.\n");
        free(line);
        return read_input(input);
    }

    *input = (int)val;
    free(line);
    return 0;
}

int positive_input(int *input) {
    if (read_input(input) == -1) {
        return -1;
    }

    while (*input <= 0) {
        printf("You can't input negative or zero values.\n");
        if (read_input(input) == -1) {
            return -1;
        }
    }
    return 0;
}


