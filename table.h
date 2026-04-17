#ifndef TABLE
#define TABLE

#include <stdio.h>

typedef struct Table {
    struct KeySpace *ks;
    int ksLen;
    int maxSize;
    FILE *file;
} Table;

typedef struct KeySpace {
    int busy;
    char *key;
    struct Item *item;
} KeySpace;

typedef struct Item {
    int offset;
    int len;
} Item;


typedef enum Err{
    ITS_OK=0,
    ERR_MEM=-1,
    ERR_INPUT=-2,
    ERR_SIZE=-3,
    ERR_EMPTY=-4,
    ERR_NOT_FOUND=-5,
    ERR_FILE=-6,
}Err;


Err create_table(Table *table, int ks_len, int maxSize, char *filename);
Err import_table(Table *table);
Err write_to_file_head(Table *table);
Err add_item(Table *table, char *key, char *info);
Err delete_item(Table *table, char *key);
Err print_item_by_key(const Table *table, char *key);
void print_table(const Table *table);
void clear_table(Table *table);
Err save_table(Table *table,const char *filename);
void free_item(Table *table, int index);
void free_table(Table* table);

#endif

