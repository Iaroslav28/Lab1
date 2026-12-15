#include <stdio.h>
#include <string.h>
#include "kvstore.h"

void printHelp(void){
    printf("Usage:\n");
    printf("kvstore --help\n");
    printf("kvstore run <commands>\n");
    printf("Commands: SET, GET, DELETE, EXISTS, SIZE\n");
}

int main(int argc, char *argv[]){
    if (argc == 2 && strcmp(argv[1], "--help") == 0){
        printHelp();
        return 0;
    }

    if (argc != 3 || strcmp(argv[1], "run") != 0){
        fprintf(stderr, "Incorret arguments\n");
        return 2;
    }

    FILE *file = fopen(argv[2], "r");
    if (file == NULL) {
        fprintf(stderr, "Unable to open file\n");
        return 1;
    }

    Store store;
    initStore(&store);
    char command[16];
    char key[65];
    char value[4097];
    int result = 0;

    while (fscanf(file, "%15s", command) == 1){
        if (strcmp(command, "SET") == 0){
            fscanf(file, "%64s %4096s", key, value);
            if (setKey(&store, key, value) == 0){
                fprintf(stderr, "Lack of memory\n");
                result = 1;
                break;
            }
        } else if (strcmp(command, "GET") == 0){
            fscanf(file, "%64s", key);
            int index = findKey(&store, key);
            if (index == -1){
                printf("NOT_FOUND\n");
            } else{
                printf("\"%s\"\n", store.entries[index].value);
            }
        } else if (strcmp(command, "DELETE") == 0){
            fscanf(file, "%64s", key);
            deleteKey(&store, key);
        } else if (strcmp(command, "EXISTS") == 0){
            fscanf(file, "%64s", key);
            if (findKey(&store, key) == -1){
                printf("false\n");
            } else{
                printf("true\n");
            }
        } else if (strcmp(command, "SIZE") == 0){
            printf("%d\n", store.size);
        }
    }

    freeStore(&store);
    fclose(file);
    return result;
}
