#include "table.h"
#include "stdlib.h"
#include "string.h"
#include "math.h"

static ITEM
*newItem(const char *key, const char *value)
{
  ITEM *new = (ITEM *)malloc(sizeof(ITEM));
  new->key   = strdup(key);
  new->value = strdup(value);
  return new;
}

HASHTABLE
*newTable()
{
  HASHTABLE *table = (HASHTABLE*)malloc(sizeof(HASHTABLE));
  table->size  = 50;
  table->count = 0;
  table->items = calloc((size_t)table->size, sizeof(ITEM *));
  return table;
}

static void
deleteItem(ITEM *item)
{
  free(item->key);
  free(item->value);
  free(item);
}

void
deleteTable(HASHTABLE *table)
{
  for (int i = 0; i < table->size; i++)
  {
    ITEM *item = table->items[i];
    if (item) deleteItem(item);
  }
  free(table->items);
  free(table);
}

static int
calcHash(const char *string, const int a, const int num)
{
  long hash = 0;
  int stringLen = strlen(string);
  for (int i = 0; i < stringLen; ++i)
  {
    hash += pow(a, stringLen - (i+1)) * *(string + i);
    hash = hash % num;
  }
  return (int)hash;
}

static int
getHash(const char* string, const int num, const int attempt)
{
  const int a = calcHash(string, PRIME1, num);
  const int b = calcHash(string, PRIME2, num);
  return (a + (attempt * (b + 1))) % num;
}

void
tableInsert(HASHTABLE *table, const char* key, const char* value)
{
  ITEM* item = newItem(key, value);
  int i = getHash(item->key, table->size, 0);
  ITEM* current = table->items[i];
  int j = 1;
  while (current != NULL)
  {
    if (current != &DELETED)
    {
      if (strcmp(current->key, key) == 0)
      {
        deleteItem(current);
        table->items[i] = item;
        return;
      }
    }
    i = getHash(item->key, table->size, j);
    current = table->items[i];
    j++;
  }
  table->items[i] = item;
  ++table->count;
}

char*
tableSearch(HASHTABLE* table, const char* key)
{
  int i = getHash(key, table->size, 0);
  ITEM* item = table->items[i];
  int j = 1;
  while (item != NULL)
  {
    if (item != &DELETED) {
      if (strcmp(item->key, key)) return item->value;
    }
    i = getHash(key, table->size, j);
    item = table->items[i];
    j++;
  }
  return NULL;
}

void
tableDelete(HASHTABLE* table, const char* key)
{
  int i = getHash(key, table->size, 0);
  ITEM* item = table->items[i];
  int j = 1;
  while (item != NULL)
  {
    if (item != &DELETED)
    {
      if (strcmp(item->key, key) == 0)
      {
        deleteItem(item);
        table->items[i] = &DELETED;
      }
    }
    i = getHash(key, table->size, j);
    item = table->items[i];
    j++;
  }
  ++table->count;
}
