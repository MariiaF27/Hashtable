#include <stdlib.h>
#include "table.h"
#include "menu.h"

int main(){
    Table *table = malloc(sizeof(Table));
    if (table == NULL) {
        return -1;
    }
    menu(table);
    return 0;
}

