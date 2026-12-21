#include <stdio.h>
#include <string.h>
 
#define SIZE 10
#define EMPTY -1
#define DELETED -2
 
static int hash_idx(int x)
{
    return x % SIZE;
}
 
static void insert_key(int table[SIZE], int x)
{
    int start = hash_idx(x);
    int first_deleted = -1;
 
    for (int i = 0; i < SIZE; i++) {
        int idx = (start + i) % SIZE;
        if (table[idx] == x) {
            return; /* 既にあれば何もしない */
        }
        if (table[idx] == DELETED && first_deleted == -1) {
            first_deleted = idx;
        }
        if (table[idx] == EMPTY) {
            table[first_deleted != -1 ? first_deleted : idx] = x;
            return;
        }
    }
 
    if (first_deleted != -1) {
        table[first_deleted] = x;
    }
}
 
static void delete_key(int table[SIZE], int x)
{
    int start = hash_idx(x);
 
    for (int i = 0; i < SIZE; i++) {
        int idx = (start + i) % SIZE;
        if (table[idx] == x) {
            table[idx] = DELETED;
            return;
        }
        if (table[idx] == EMPTY) {
            return;
        }
    }
}
 
static void find_key(const int table[SIZE], int x)
{
    int start = hash_idx(x);
 
    for (int i = 0; i < SIZE; i++) {
        int idx = (start + i) % SIZE;
        if (table[idx] == x) {
            printf("FOUND\n");
            return;
        }
        if (table[idx] == EMPTY) {
            printf("NOT_FOUND\n");
            return;
        }
    }
 
    printf("NOT_FOUND\n");
}
 
int main(void)
{
    int table[SIZE];
    for (int i = 0; i < SIZE; i++) table[i] = EMPTY;
 
    int q;
    if (scanf("%d", &q) != 1) return 0;
 
    char cmd[16];
    int x;
    for (int i = 0; i < q; i++) {
        if (scanf("%15s %d", cmd, &x) != 2) break;
 
        if (strcmp(cmd, "insert") == 0) {
            insert_key(table, x);
        } else if (strcmp(cmd, "delete") == 0) {
            delete_key(table, x);
        } else if (strcmp(cmd, "find") == 0) {
            find_key(table, x);
        }
    }
 
    return 0;
}