#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 11

struct DataItem {
    int key;
    int status;
    };

struct DataItem hashTable[TABLE_SIZE];

int hashFunction(int key) {
    return key % TABLE_SIZE;
    }

void initTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        hashTable[i].key = -1;
        hashTable[i].status = 0;
        }
    }

void insert(int key) {
    int hashIndex = hashFunction(key);
    int i = 0;

    while (i < TABLE_SIZE) {
        int probeIndex = (hashIndex + i * i) % TABLE_SIZE;

        if (hashTable[probeIndex].status == 0) {
            hashTable[probeIndex].key = key;
            hashTable[probeIndex].status = 1;
            printf("Inserted key %d at index %d (i=%d)\n", key, probeIndex, i);
            return;
            }

        if (hashTable[probeIndex].key == key) {
            printf("Key %d already exists at index %d\n", key, probeIndex);
            return;
            }

        i++;
        }

    printf("Hash table is full or insertion failed for key %d\n", key);
    }

int search(int key) {
    int hashIndex = hashFunction(key);
    int i = 0;

    while (i < TABLE_SIZE) {
        int probeIndex = (hashIndex + i * i) % TABLE_SIZE;

        if (hashTable[probeIndex].status == 0) {
            printf("Key %d not found.\n", key);
            return -1;
            }

        if (hashTable[probeIndex].status == 1 && hashTable[probeIndex].key == key) {
            printf("Key %d found at index %d (probed %d times)\n", key, probeIndex, i);
            return probeIndex;
            }

        i++;
        }

    printf("Key %d not found.\n", key);
    return -1;
    }

void display() {
    printf("Hash Table:\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (hashTable[i].status == 1) {
            printf("Index %d: Key %d\n", i, hashTable[i].key);
            }
        else {
            printf("Index %d: EMPTY\n", i);
            }
        }
    }

int main() {
    initTable();

    insert(5);
    insert(16);
    insert(27);
    insert(6);
    insert(17);

    printf("\n");
    display();
    printf("\n");

    search(5);
    search(16);
    search(27);
    search(50);
    search(17);

    return 0;
    }