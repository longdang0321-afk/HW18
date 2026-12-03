#include "hash.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEARCHES 100000
#define CSV_FILE "dataset_id_ascending(100 sampled).csv"

static int read_students(Student students[])
{
    FILE *file = fopen(CSV_FILE, "r");
    if (!file)
    {
        perror(CSV_FILE);
        return 0;
    }
    char line[512];
    int count = 0;
    if (fgets(line, sizeof line, file))
    {
        while (count < STUDENTS && fgets(line, sizeof line, file))
        {
            Student *p = &students[count];
            if (sscanf(line, "%d,%63[^,],%*[^,],%d,%d,%d", &p->id, p->name,
                       &p->korean, &p->english, &p->math) != 5)
                break;
            p->total = p->korean + p->english + p->math;
            count++;
        }
    }
    fclose(file);
    return count == STUDENTS;
}

static int compare_id(const void *a, const void *b)
{
    const Student *x = a, *y = b;
    return (x->id > y->id) - (x->id < y->id);
}

static void print_time(const char *method, clock_t start, clock_t end)
{
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;
    printf("%-16s %12.3f %15.2f\n", method, seconds * 1000,
           seconds * 1e9 / SEARCHES);
}

int main(void)
{
    Student students[STUDENTS], sorted[STUDENTS];
    HashTable tables[3], nonprime;
    const char *names[] = {"Division", "Mid-Square", "Folding"};
    if (!read_students(students))
    {
        fprintf(stderr, "Expected 100 student records in %s\n", CSV_FILE);
        return 1;
    }
    for (int i = DIVISION; i <= FOLDING; i++)
        build_table(&tables[i], PRIME_M, (Method)i, students);
    build_table(&nonprime, NONPRIME_M, DIVISION, students);

    puts("[Experiment 1] Prime vs Non-Prime");
    puts("m    s    Capacity    Collisions");
    printf("%-4d %-4d %-11d %d\n", PRIME_M, SLOTS, PRIME_M * SLOTS,
           tables[DIVISION].collisions);
    printf("%-4d %-4d %-11d %d\n", NONPRIME_M, SLOTS, NONPRIME_M * SLOTS,
           nonprime.collisions);

    puts("\n[Experiment 2] Hash Functions");
    puts("Method       Collisions   Max Probe Length");
    for (int i = DIVISION; i <= FOLDING; i++)
        printf("%-12s %-12d %d\n", names[i], tables[i].collisions, tables[i].max_probe);
    puts("Bucket   Division   Mid-Square   Folding");
    for (int b = 0; b < PRIME_M; b++)
        printf("%-8d %-10d %-12d %d\n", b, tables[DIVISION].distribution[b],
               tables[MID_SQUARE].distribution[b], tables[FOLDING].distribution[b]);

    memcpy(sorted, students, sizeof sorted);
    qsort(sorted, STUDENTS, sizeof sorted[0], compare_id);
    srand((unsigned)time(NULL));
    volatile int key = students[rand() % STUDENTS].id;
    const Student *volatile hash_result;
    const Student *volatile binary_result;

    clock_t start = clock();
    for (int i = 0; i < SEARCHES; i++)
        hash_result = hash_search(&tables[DIVISION], key);
    clock_t middle = clock();
    for (int i = 0; i < SEARCHES; i++)
        binary_result = binary_search(sorted, key);
    clock_t end = clock();

    if (!hash_result || !binary_result || hash_result->id != binary_result->id)
        return 1;
    printf("\n[Experiment 3] Search Performance\nSearches: %d\n", SEARCHES);
    printf("ID: %d  Name: %s  Korean: %d  English: %d  Math: %d  Total: %d\n",
           hash_result->id, hash_result->name, hash_result->korean,
           hash_result->english, hash_result->math, hash_result->total);
    puts("Method             Total (ms)    Average (ns)");
    print_time("Hash Search", start, middle);
    print_time("Binary Search", middle, end);
    return 0;
}
