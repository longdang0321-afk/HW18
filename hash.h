#ifndef HASH_H
#define HASH_H

#define STUDENTS 100
#define PRIME_M 101
#define NONPRIME_M 100
#define SLOTS 2

typedef struct
{
    int id;
    char name[64];
    int korean, english, math, total;
} Student;

typedef enum
{
    DIVISION,
    MID_SQUARE,
    FOLDING
} Method;

typedef struct
{
    int m;
    Method method;
    const Student *slots[PRIME_M * SLOTS];
    int distribution[PRIME_M];
    int collisions, max_probe;
} HashTable;

void build_table(HashTable *table, int m, Method method, const Student students[]);
const Student *hash_search(const HashTable *table, int id);
const Student *binary_search(const Student sorted[], int id);

#endif
