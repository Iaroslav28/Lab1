#ifndef KVSTORE_H
#define KVSTORE_H

typedef struct{
    char key[65];
    char value[4097];
} Entry;

typedef struct{
    Entry *entries;
    int size;
    int capacity;
} Store;

void initStore(Store *store);
int findKey(Store *store, char key[]);
int setKey(Store *store, char key[], char value[]);
void deleteKey(Store *store, char key[]);
void freeStore(Store *store);

#endif
