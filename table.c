#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "table.h"



Err create_table(Table *table, int ks_len, int maxSize, char *filename) {
    table->ksLen = ks_len;
    table->maxSize = maxSize;
    table->ks = malloc(table->maxSize * sizeof(KeySpace));

    if (!table->ks) {
        return ERR_MEM;
    }

    for (int i = 0; i < table->maxSize; i++) {
        table->ks[i].busy = 0;
        table->ks[i].key = NULL;
        table->ks[i].item = NULL;
    }

    table->file = fopen(filename, "rb+");
    if (!table->file) {
        table->file = fopen(filename, "wb+");
        if (!table->file) {
            free(table->ks);
            return ERR_FILE;
        }
    }

    return ITS_OK;
}


Err check_file(FILE *file) {
    if (file == NULL){
        return ERR_FILE;
    }

    char *title = malloc(5 * sizeof(char));
    if (!title) {
        return ERR_MEM;
    }
    memset(title, 0, 5);

    fseek(file, 0, SEEK_END);
    if (ftell(file) < 12){
        free(title);
        return ERR_EMPTY;
    }

    fseek(file, 0, SEEK_SET);

    size_t read_count = fread(title, sizeof(char), 4, file);
    if (read_count != 4) {
        free(title);
        return ERR_FILE;
    }
    title[4] = '\0';

    if (strcmp(title, "lab3") != 0){
        free(title);
        return ERR_FILE;
    }

    free(title);
    return ITS_OK;
}


Err import_table(Table *table) {
    FILE *file = table->file;

    if (check_file(file) == -1) {
        return ERR_FILE;
    }

    fread(&table->maxSize, sizeof(int), 1, file);
    fread(&table->ksLen, sizeof(int), 1, file);

    if (table->ksLen > table->maxSize) {
        return ERR_SIZE;
    }

    table->ks = realloc(table->ks, table->maxSize * sizeof(KeySpace));
    if (!table->ks) {
        return ERR_MEM;
    }

    int key_len = 0;

    for (int i = 0; i < table->maxSize; i++) {
        fread(&table->ks[i].busy, sizeof(int), 1, file);

        if (table->ks[i].busy != 0) {
            fread(&key_len, sizeof(int), 1, file);

            char *key = malloc(key_len + 1);
            if (!key) {
                return ERR_MEM;
            }

            size_t read_count = fread(key, sizeof(char), key_len, file);
            if (read_count != (size_t)key_len) {
                free(key);
                return ERR_FILE;
            }

            key[key_len] = '\0';
            table->ks[i].key = key;

            table->ks[i].item = malloc(sizeof(Item));
            if (!table->ks[i].item) {
                free(key);
                return ERR_MEM;
            }

            fread(&table->ks[i].item->len, sizeof(int), 1, file);
            table->ks[i].item->offset = ftell(file);
            fseek(file, table->ks[i].item->len, SEEK_CUR);
        } else {
            table->ks[i].key = NULL;
            table->ks[i].item = NULL;
        }
    }

    return ITS_OK;
}

Err read_info(FILE *file, int offset, int len, char *buffer){
    fseek(file, offset, SEEK_SET);
    fread(buffer, sizeof(char), len, file);

    return ITS_OK;
}

unsigned int h1(char *key, int m) {
    unsigned int hash = 0;
    while (*key)
        hash = (hash * 31 + *key++) % m;
    return hash;
}

unsigned int h2(char *key, int m) {
    unsigned int hash = 0;
    while (*key)
        hash = (hash * 17 + *key++) % (m - 1);
    return (hash % (m - 1)) + 1; // от 1 до m-1
}

unsigned int hash(char *key, int m, int i) {
    return (h1(key, m) + i * h2(key, m)) % m;
}

int find_key(const Table *table, char *key) {
    int m = table->maxSize;

    for (int i = 0; i < m; i++) {
        int j = hash(key, m, i);

        if (table->ks[j].busy == 0) 
            return -1;

        if (table->ks[j].busy == 1 && strcmp(table->ks[j].key, key) == 0)
            return j; 
    }
    return -1;
}

Err add_item(Table *table, char *key, char *info) {
    int m = table->maxSize;
    int info_len = strlen(info);
    int offset;

    for (int i = 0; i < m; i++) {
        int j = hash(key, m, i);

        if (table->ks[j].busy == 1 && strcmp(table->ks[j].key, key) == 0) {
            return ERR_INPUT;
        }

        if (table->ks[j].busy != 1) {
            table->ks[j].busy = 1;
            table->ks[j].key = strdup(key);

            fseek(table->file, 0, SEEK_END);
            fwrite(&info_len, sizeof(int), 1, table->file);
            offset = ftell(table->file);
            fwrite(info, sizeof(char), info_len, table->file);

            table->ks[j].item = malloc(sizeof(Item));
            table->ks[j].item->offset = offset;
            table->ks[j].item->len = info_len;

            table->ksLen++;
            return ITS_OK;
        }
    }

    return ERR_SIZE;
}


Err delete_item(Table *table, char *key) {
    int index = find_key(table, key);
    if (index == -1) {
        return ERR_NOT_FOUND;
    }

    table->ks[index].busy = -1;
    free(table->ks[index].key); 
    table->ks[index].key = NULL;

    if (table->ks[index].item) {
        free(table->ks[index].item);
        table->ks[index].item = NULL;
    }

    table->ksLen--;

    return ITS_OK;
}


Err print_item_by_key(const Table *table, char *key) {
    int index = find_key(table, key);

    if (index == -1 || table->ks[index].busy != 1) {
        return ERR_NOT_FOUND;
    }

    int len = table->ks[index].item->len;
    char *buffer = malloc(len + 1);
    if (!buffer) {
        return ERR_MEM;
    }

    if (read_info(table->file, table->ks[index].item->offset, len, buffer) == -1) {
        free(buffer);
        return ERR_FILE;
    }

    buffer[len] = '\0';
    printf("%s\n", buffer);

    free(buffer);
    return ITS_OK;
}



void clear_table(Table *table){
    int first_free = 0;
    for (int i = table->ksLen - 1; i >= 0; i--) {
        if (table->ks[i].busy) {
            if (i == first_free) {
                first_free++;
            }
            else {
                while (table->ks[first_free].busy) {
                    first_free++;
                    if (first_free >= table->ksLen){
                        break;
                    }
                }
                if (i < first_free){
                    break;
                }
                free_item(table, first_free);
                table->ks[first_free] = table->ks[i];
                table->ks[i].busy = 0;
                first_free++;
                table->ksLen--;
            }
        }
    }
    for (int i = table->ksLen - 1; i >= 0; i--) {
        if (!table->ks[i].busy) {
            free_item(table, i);
            table->ksLen--;
        }
    }
}



Err save_table(Table *table, const char *filename) {
    FILE *tempFile = fopen("tempfile.bin", "wb+");
    if (!tempFile) {
        return ERR_FILE;
    }

    fwrite("lab3", sizeof(char), 4, tempFile);
    fwrite(&table->maxSize, sizeof(int), 1, tempFile);
    fwrite(&table->ksLen, sizeof(int), 1, tempFile);

    for (int i = 0; i < table->maxSize; i++) {
        fwrite(&table->ks[i].busy, sizeof(int), 1, tempFile);

        if (table->ks[i].busy != 0) {
            int key_len = strlen(table->ks[i].key);
            fwrite(&key_len, sizeof(int), 1, tempFile);
            fwrite(table->ks[i].key, sizeof(char), key_len, tempFile);

            int info_len = table->ks[i].item->len;
            fwrite(&info_len, sizeof(int), 1, tempFile);

            char *buffer = malloc(info_len);
            if (!buffer) {
                fclose(tempFile);
                return ERR_MEM;
            }

            if (read_info(table->file, table->ks[i].item->offset, info_len, buffer) == -1) {
                free(buffer);
                fclose(tempFile);
                return ERR_FILE;
            }

            fwrite(buffer, sizeof(char), info_len, tempFile);
            free(buffer);
        }
    }
    fclose(tempFile);
    fclose(table->file);

    if (remove(filename) != 0) {
        return ERR_FILE;
    }

    if (rename("tempfile.bin", filename) != 0) {
        return ERR_FILE;
    }
    table->file = fopen(filename, "rb+");
    if (!table->file) {
        return ERR_FILE;
    }
    return ITS_OK;
}


Err write_to_file_head(Table *table){
    fseek(table->file, 0, SEEK_SET);
    fwrite("lab3", sizeof(char), 4, table->file);

    return ITS_OK;
}



void print_table(const Table *table) {
    FILE *file = table->file;

    printf("Printing table:\n");
    printf("%-4s | %-4s | %-10s | %s\n\n", "ind", "busy", "key", "info");

    for (int i = 0; i < table->maxSize; i++) {
        if (table->ks[i].busy == 1) {
            int len = table->ks[i].item->len;
            char *buffer = malloc(len + 1);

            if (!buffer) {
                return;
            }

            if (read_info(file, table->ks[i].item->offset, len, buffer) == -1) {
                printf("Error reading info at index %d\n", i);
                free(buffer);
                continue;
            }

            buffer[len] = '\0';
            printf("%-4d | %-4d | %-10s | %s\n", i, table->ks[i].busy, table->ks[i].key, buffer);

            free(buffer);
        } else {
            printf("%-4d | %-4d | ...\n", i, table->ks[i].busy);
        }
    }
}

void free_item(Table *table, int index){
    if (table->ks[index].key){
        free(table->ks[index].key);
        if (table->ks[index].item){
            free(table->ks[index].item);
        }
    }
}

void free_table(Table* table) {
    if (!table) return;

    for (int i = 0; i < table->maxSize; i++) {
        if (table->ks[i].busy != 0) {
            free_item(table, i);
        }
    }

    free(table->ks);

    if (table->file) {
        fclose(table->file);
    }

    free(table);
}


