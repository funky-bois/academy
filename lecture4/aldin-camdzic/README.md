# Hash Table with Linked Lists

## The Problem

So the first version I made was okay for the lesson but it had a problem. When you hash two different keys, they can give you the same hash value:

```c
hash("key1") == hash("key2") // both return same index
```

In my first version, if two keys had the same hash, one would overwrite the other. That's bad because you lose data.

## The Fix

I fixed it by using linked lists. Now instead of storing one entry at each index, I store a linked list of entries. Each entry has a `next` pointer:

```c
typedef struct Entry {
  string key;
  int value;
  struct Entry *next;
} Entry;
```

So `entries[index]` is actually a pointer to a list of entries that all have the same hash.

When I want to find a key, I go through the list:
```c
Entry *entry = entries[index];

while (entry) {
  if (strcmp(entry->key, key) == 0) return entry->value;
  
  entry = entry->next;
}
```

## Example

If `hash("key1")` and `hash("key2")` both equal 42, then:
```
entries[42] -> [key1, value1] -> [key2, value2] -> NULL
```

When I look for "key2", I go to index 42, check the first entry (key1), doesn't match, then check the next one (key2), found it!

## Why I Did This

The first version was fine for learning but I wanted to make it better. This way it handles collisions properly and doesn't lose data. This is how real hash tables work.
