#include <paroot.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 256

typedef struct {
  string key;
  int value;
  bool occupied;
  bool deleted;
} Entry;

typedef struct {
  Entry *entries;
  int size;
} HashTable;

int hash(string key) {
  unsigned long hash = 5381;

  char *ptr = key;

  while (*ptr != '\0') {
    hash = ((hash << 5) + hash) + *ptr;

    ptr++;
  }

  return hash % CAPACITY;
}

HashTable *hashtable_create(void) {
  HashTable *hashtable = malloc(sizeof(HashTable));

  if (hashtable == NULL) {
    printf("Failed to allocate memory for hash table!\n");

    exit(1);
  }

  hashtable->entries = calloc(CAPACITY, sizeof(Entry));

  if (hashtable->entries == NULL) {
    printf("Failed to allocate memory for entries!\n");

    free(hashtable);

    exit(1);
  }

  hashtable->size = 0;

  return hashtable;
}

void hashtable_destroy(HashTable *hashtable) {
  for (int i = 0; i < CAPACITY; i++) {
    Entry *entry = hashtable->entries + i;

    if (entry->occupied) {
      free(entry->key);
    }
  }

  free(hashtable->entries);
  free(hashtable);
}

void hashtable_add(HashTable *hashtable, string key, int value) {
  int index = hash(key);
  int first_deleted = -1;

  for (int i = 0; i < CAPACITY; i++) {
    int pos = (index + i) % CAPACITY;

    Entry *entry = hashtable->entries + pos;

    if (entry->deleted && first_deleted == -1) {
      first_deleted = pos;
    }

    if (!entry->occupied && !entry->deleted) {
      int insert_pos = (first_deleted != -1) ? first_deleted : pos;

      Entry *insert_entry = hashtable->entries + insert_pos;

      insert_entry->key = malloc(strlen(key) + 1);

      strcpy(insert_entry->key, key);

      insert_entry->value = value;
      insert_entry->occupied = true;
      insert_entry->deleted = false;

      hashtable->size++;

      return;
    }

    if (entry->occupied && !entry->deleted && strcmp(entry->key, key) == 0) {
      entry->value = value;

      return;
    }
  }

  if (first_deleted != -1) {
    Entry *entry = hashtable->entries + first_deleted;

    entry->key = malloc(strlen(key) + 1);

    strcpy(entry->key, key);

    entry->value = value;
    entry->occupied = true;
    entry->deleted = false;

    hashtable->size++;

    return;
  }

  printf("Hash table is full!\n");

  exit(1);
}

bool hashtable_exists(HashTable *hashtable, string key) {
  int index = hash(key);

  for (int i = 0; i < CAPACITY; i++) {
    int pos = (index + i) % CAPACITY;

    Entry *entry = hashtable->entries + pos;

    if (!entry->occupied && !entry->deleted) {
      return false;
    }

    if (entry->occupied && !entry->deleted && strcmp(entry->key, key) == 0) {
      return true;
    }
  }

  return false;
}

int hashtable_get(HashTable *hashtable, string key) {
  int index = hash(key);

  for (int i = 0; i < CAPACITY; i++) {
    int pos = (index + i) % CAPACITY;

    Entry *entry = hashtable->entries + pos;

    if (!entry->occupied && !entry->deleted) {
      printf("Key not found: %s\n", key);

      exit(1);
    }

    if (entry->occupied && !entry->deleted && strcmp(entry->key, key) == 0) {
      return entry->value;
    }
  }

  printf("Key not found: %s\n", key);

  exit(1);
}

void hashtable_remove(HashTable *hashtable, string key) {
  int index = hash(key);

  for (int i = 0; i < CAPACITY; i++) {
    int pos = (index + i) % CAPACITY;

    Entry *entry = hashtable->entries + pos;

    if (!entry->occupied && !entry->deleted) {
      return;
    }

    if (entry->occupied && !entry->deleted && strcmp(entry->key, key) == 0) {
      free(entry->key);

      entry->key = NULL;
      entry->deleted = true;

      hashtable->size--;

      return;
    }
  }
}

int main(void) {
  HashTable *hashtable = hashtable_create();

  hashtable_add(hashtable, "John Doe", 25);
  hashtable_add(hashtable, "Jane Smith", 30);
  hashtable_add(hashtable, "Jim Beam", 22);

  printf("Before delete:\n");
  printf("John Doe: %d\n", hashtable_get(hashtable, "John Doe"));
  printf("Jane Smith: %d\n", hashtable_get(hashtable, "Jane Smith"));
  printf("Jim Beam: %d\n", hashtable_get(hashtable, "Jim Beam"));

  printf("\nDeleting Jane Smith...\n");
  hashtable_remove(hashtable, "Jane Smith");

  printf("\nAfter delete:\n");
  printf("John Doe exists: %s\n",
         hashtable_exists(hashtable, "John Doe") ? "true" : "false");
  printf("Jane Smith exists: %s\n",
         hashtable_exists(hashtable, "Jane Smith") ? "true" : "false");
  printf("Jim Beam exists: %s\n",
         hashtable_exists(hashtable, "Jim Beam") ? "true" : "false");

  printf("\nRe-adding Jane Smith with new value...\n");
  hashtable_add(hashtable, "Jane Smith", 99);
  printf("Jane Smith: %d\n", hashtable_get(hashtable, "Jane Smith"));

  hashtable_destroy(hashtable);
}
