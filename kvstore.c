#include <stdlib.h>
#include <string.h>
#include "kvstore.h"

void initStore(Store *store){
    store->entries = NULL;
    store->size = 0;
    store->capacity = 0;
}

int findKey(Store *store, char key[]){
    for (int i = 0; i < store->size; i += 1) {
        if (strcmp(store->entries[i].key, key) == 0){
            return i;
        }
    }
    return -1;
}

int setKey(Store *store, char key[], char value[]){
    int index = findKey(store, key);
    if (index != -1){
        strcpy(store->entries[index].value, value);
        return 1;
    }

    if (store->size == store->capacity){
        int newCapacity;
        Entry *newEntries;

        if (store->capacity == 0){
            newCapacity = 4;
        } else{
            newCapacity = store->capacity * 2;
        }

        newEntries = realloc(store->entries, newCapacity * sizeof(Entry));
        if (newEntries == NULL){
            return 0;
        }

        store->entries = newEntries;
        store->capacity = newCapacity;
    }

    strcpy(store->entries[store->size].key, key);
    strcpy(store->entries[store->size].value, value);
    store->size += 1;
    return 1;
}

void deleteKey(Store *store, char key[]){
    int index = findKey(store, key);

    if (index != -1) {
        for (int i = index; i < store->size - 1; i += 1){
            store->entries[i] = store->entries[i + 1];
        }
        store->size -= 1;
    }
}

void freeStore(Store *store){
    free(store->entries);
}
