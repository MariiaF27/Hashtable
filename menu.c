#include <stdio.h>
#include <string.h>
#include "table.h"
#include "input.h"
#include <stdlib.h>

void show_menu(){
    printf("\n1. Create table\n");
    printf("2. Add item\n");
    printf("3. Delete item\n");
    printf("4. Print item with key\n");
    printf("5. Print table\n");
    printf("6. Clear table\n");
    printf("7. Save table\n");
    printf("8. Import table\n");
    printf("0. Exit\n\n");
    printf("Enter your choice:\n");
}

int menu(Table *table) {
    int choice = -1;
    Err check = ITS_OK;
    int is_initialized = 0;

    char *key = NULL;
    char *info = NULL;
    char *filename = NULL;

    do {
        show_menu();

        if (read_input(&choice) == -1) {
            clear_table(table);
            free_table(table);
            free(key);
            free(info);
            free(filename);
            return 0;
        }

        if (choice < 0 || choice > 8) {
            printf("Invalid choice! Please input a number once more\n");
            continue;
        }

        switch (choice) {
            case 1: {
                int maxSize;
                printf("Enter maxSize of the table:\n");
                if (positive_input(&maxSize) == -1)
                    break;

                printf("Enter filename:\n");
                if (get_string_input(&filename) == -1)
                    break;

                check = create_table(table, 0, maxSize, filename);
                if (check == ITS_OK)
                    write_to_file_head(table);
                is_initialized = 1;
                break;
            }

            case 2:
                if (!is_initialized) {
                    printf("Table is not initialized! Please create or import it first.\n");
                    break;
                }

                printf("Enter key:\n");
                if (get_string_input(&key) == -1)
                    break;

                printf("Enter info:\n");
                if (get_string_input(&info) == -1)
                    break;

                check = add_item(table, key, info);
                break;

            case 3:
                if (!is_initialized) {
                    printf("Table is not initialized! Please create or import it first.\n");
                    break;
                }

                printf("Enter key:\n");
                if (get_string_input(&key) == -1)
                    break;

                check = delete_item(table, key);
                break;

            case 4:
                if (!is_initialized) {
                    printf("Table is not initialized! Please create or import it first.\n");
                    break;
                }

                printf("Enter key:\n");
                if (get_string_input(&key) == -1)
                    break;

                check = print_item_by_key(table, key);
                break;

            case 5:
                if (!is_initialized) {
                    printf("Table is not initialized! Please create or import it first.\n");
                    break;
                }

                print_table(table);
                break;

            case 6:
                if (!is_initialized) {
                    printf("Table is not initialized! Please create or import it first.\n");
                    break;
                }

                clear_table(table);
                break;

            case 7:
                if (!is_initialized) {
                    printf("Table is not initialized! Please create or import it first.\n");
                    break;
                }

                save_table(table, filename);
                break;

            case 8:
                printf("Enter filename:\n");
                if (get_string_input(&filename) == -1)
                    break;

                check = create_table(table, 0, 1, filename);
                if (check != ITS_OK)
                    break;

                check = import_table(table);
                is_initialized = 1;
                break;

            case 0:
                clear_table(table);
                free_table(table);
                free(key);
                free(info);
                free(filename);
                return 0;

            default:
                printf("Unknown command\n");
        }
        
        if (check == ERR_MEM) {
            printf("Error with memory\n");
            return 0;
        } else if (check == ERR_INPUT) {
            printf("Incorrect data\n");
        } else if (check == ERR_SIZE) {
            printf("Max size was reached. Delete or clear\n");
        } else if (check == ERR_NOT_FOUND) {
            printf("No such elements\n");
        } else if (check == ERR_EMPTY) {
            printf("Table is empty\n");
        } else if (check == ERR_FILE) {
            printf("Error with file\n");
        } else if (check == ITS_OK) {
            printf("No error\n");
        } else {
            return 0;
        }

        check = ITS_OK; 

    } while (1);
}

