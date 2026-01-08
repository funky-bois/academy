#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

/* VECTOR (DYNAMIC ARRAY) */

typedef struct
{
    int *data;
    int size;
    int capacity;
} Vector;

static int next_power_of_two(int n)
{
    int power = 16;
    while (power < n)
        power <<= 1;
    return power;
}

static void vector_resize(Vector *v, int new_capacity)
{
    int *new_data = malloc(sizeof(int) * new_capacity);
    for (int i = 0; i < v->size; i++)
        *(new_data + i) = *(v->data + i);

    free(v->data);
    v->data = new_data;
    v->capacity = new_capacity;
}

Vector *vector_create(int initial_capacity)
{
    Vector *v = malloc(sizeof(Vector));
    v->capacity = next_power_of_two(initial_capacity);
    v->size = 0;
    v->data = malloc(sizeof(int) * v->capacity);
    return v;
}

int vector_size(Vector *v) { return v->size; }
int vector_capacity(Vector *v) { return v->capacity; }
bool vector_is_empty(Vector *v) { return v->size == 0; }

int vector_at(Vector *v, int index)
{
    if (index < 0 || index >= v->size)
    {
        printf("Index out of bounds\n");
        exit(1);
    }
    return *(v->data + index);
}

void vector_push(Vector *v, int item)
{
    if (v->size == v->capacity)
        vector_resize(v, v->capacity * 2);

    *(v->data + v->size) = item;
    v->size++;
}

void vector_insert(Vector *v, int index, int item)
{
    if (index < 0 || index > v->size)
        return;

    if (v->size == v->capacity)
        vector_resize(v, v->capacity * 2);

    for (int i = v->size; i > index; i--)
        *(v->data + i) = *(v->data + i - 1);

    *(v->data + index) = item;
    v->size++;
}

void vector_prepend(Vector *v, int item)
{
    vector_insert(v, 0, item);
}

int vector_pop(Vector *v)
{
    if (vector_is_empty(v))
        return -1;

    int value = *(v->data + v->size - 1);
    v->size--;

    if (v->size > 0 && v->size == v->capacity / 4)
        vector_resize(v, v->capacity / 2);

    return value;
}

void vector_delete(Vector *v, int index)
{
    if (index < 0 || index >= v->size)
        return;

    for (int i = index; i < v->size - 1; i++)
        *(v->data + i) = *(v->data + i + 1);

    v->size--;

    if (v->size > 0 && v->size == v->capacity / 4)
        vector_resize(v, v->capacity / 2);
}

void vector_remove(Vector *v, int item)
{
    for (int i = 0; i < v->size; i++)
    {
        if (*(v->data + i) == item)
        {
            vector_delete(v, i);
            i--;
        }
    }
}

int vector_find(Vector *v, int item)
{
    for (int i = 0; i < v->size; i++)
        if (*(v->data + i) == item)
            return i;
    return -1;
}

void vector_free(Vector *v)
{
    free(v->data);
    free(v);
}

/* HASH TABLE */

typedef struct
{
    char *key;
    int value;
    bool occupied;
    bool deleted;
} HashItem;

typedef struct
{
    HashItem *items;
    int size;
    int capacity;
} HashTable;

static unsigned int hash(const char *key, int m)
{
    unsigned int h = 0;
    while (*key)
        h = (h * 31 + *key++) % m;
    return h;
}

static void ht_resize(HashTable *ht);

HashTable *ht_create(int capacity)
{
    HashTable *ht = malloc(sizeof(HashTable));
    ht->capacity = capacity;
    ht->size = 0;
    ht->items = calloc(capacity, sizeof(HashItem));
    return ht;
}

void ht_add(HashTable *ht, const char *key, int value)
{
    if ((float)ht->size / ht->capacity > 0.7)
        ht_resize(ht);

    unsigned int idx = hash(key, ht->capacity);

    while (ht->items[idx].occupied && !ht->items[idx].deleted)
    {
        if (strcmp(ht->items[idx].key, key) == 0)
        {
            ht->items[idx].value = value;
            return;
        }
        idx = (idx + 1) % ht->capacity;
    }

    ht->items[idx].key = strdup(key);
    ht->items[idx].value = value;
    ht->items[idx].occupied = true;
    ht->items[idx].deleted = false;
    ht->size++;
}

bool ht_exists(HashTable *ht, const char *key)
{
    unsigned int idx = hash(key, ht->capacity);

    while (ht->items[idx].occupied)
    {
        if (!ht->items[idx].deleted &&
            strcmp(ht->items[idx].key, key) == 0)
            return true;
        idx = (idx + 1) % ht->capacity;
    }
    return false;
}

int ht_get(HashTable *ht, const char *key)
{
    unsigned int idx = hash(key, ht->capacity);

    while (ht->items[idx].occupied)
    {
        if (!ht->items[idx].deleted &&
            strcmp(ht->items[idx].key, key) == 0)
            return ht->items[idx].value;
        idx = (idx + 1) % ht->capacity;
    }
    return -1;
}

void ht_remove(HashTable *ht, const char *key)
{
    unsigned int idx = hash(key, ht->capacity);

    while (ht->items[idx].occupied)
    {
        if (!ht->items[idx].deleted &&
            strcmp(ht->items[idx].key, key) == 0)
        {
            ht->items[idx].deleted = true;
            free(ht->items[idx].key);
            ht->size--;
            return;
        }
        idx = (idx + 1) % ht->capacity;
    }
}

static void ht_resize(HashTable *ht)
{
    int old_capacity = ht->capacity;
    HashItem *old_items = ht->items;

    ht->capacity *= 2;
    ht->items = calloc(ht->capacity, sizeof(HashItem));
    ht->size = 0;

    for (int i = 0; i < old_capacity; i++)
    {
        if (old_items[i].occupied && !old_items[i].deleted)
            ht_add(ht, old_items[i].key, old_items[i].value);
    }
    free(old_items);
}

void ht_free(HashTable *ht)
{
    for (int i = 0; i < ht->capacity; i++)
        if (ht->items[i].occupied && !ht->items[i].deleted)
            free(ht->items[i].key);

    free(ht->items);
    free(ht);
}

/* TEST */

int main()
{
    Vector *v = vector_create(5);

    vector_push(v, 10);
    vector_push(v, 20);
    vector_prepend(v, 5);
    vector_insert(v, 1, 7);

    printf("Vector size: %d\n", vector_size(v));
    printf("Element at index 1: %d\n", vector_at(v, 1));

    vector_remove(v, 10);
    vector_pop(v);

    vector_free(v);

    HashTable *ht = ht_create(8);
    ht_add(ht, "one", 1);
    ht_add(ht, "two", 2);
    ht_add(ht, "three", 3);

    printf("Exists 'two': %d\n", ht_exists(ht, "two"));
    printf("Value of 'three': %d\n", ht_get(ht, "three"));

    ht_remove(ht, "two");
    printf("Exists 'two': %d\n", ht_exists(ht, "two"));

    ht_free(ht);

    return 0;
}
