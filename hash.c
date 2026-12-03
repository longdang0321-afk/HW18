#include "hash.h"
#include <stddef.h>

static int bucket(int id, int m, Method method)
{
    if (method == MID_SQUARE)
    {
        long long square = (long long)id * id;
        int digits = 1;
        for (long long n = square; n >= 10; n /= 10)
            digits++;
        /* Keep three central digits; discard the extra digit on the left. */
        for (int i = 0; i < (digits - 3) / 2; i++)
            square /= 10;
        return (int)(square % 1000) % m;
    }
    if (method == FOLDING)
    {
        int sum = 0;
        /* Add three-digit groups, starting from the right. */
        while (id > 0)
        {
            sum += id % 1000;
            id /= 1000;
        }
        return sum % m;
    }
    return id % m;
}

void build_table(HashTable *table, int m, Method method, const Student students[])
{
    *table = (HashTable){.m = m, .method = method};
    for (int i = 0; i < STUDENTS; i++)
    {
        int home = bucket(students[i].id, m, method);
        int pos = home * SLOTS;
        int probes = 1;
        table->distribution[home]++;
        while (table->slots[pos] != NULL)
        {
            table->collisions++;
            probes++;
            pos = (pos + 1) % (m * SLOTS);
        }
        table->slots[pos] = &students[i];
        if (probes > table->max_probe)
            table->max_probe = probes;
    }
}

const Student *hash_search(const HashTable *table, int id)
{
    int pos = bucket(id, table->m, table->method) * SLOTS;
    while (table->slots[pos] != NULL)
    {
        if (table->slots[pos]->id == id)
            return table->slots[pos];
        pos = (pos + 1) % (table->m * SLOTS);
    }
    return NULL;
}

const Student *binary_search(const Student sorted[], int id)
{
    int low = 0, high = STUDENTS - 1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        if (sorted[mid].id == id)
            return &sorted[mid];
        if (sorted[mid].id < id)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return NULL;
}
