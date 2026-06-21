#ifndef TABLE_H_
#define TABLE_H_

#include "stdlib.h"

#define PRIME1 53
#define PRIME2 59

typedef struct {
  char *key;
  char *value;
} ITEM;

typedef struct {
  int size;
  int count;
  ITEM** items;
} HASHTABLE;

static ITEM DELETED = { NULL, NULL };

HASHTABLE
*newTable();

void
deleteTable(HASHTABLE *table);

void
tableInsert(HASHTABLE *table, const char* key, const char* value);

char*
tableSearch(HASHTABLE* table, const char* key);

void
tableDelete(HASHTABLE* table, const char* key);

#endif // TABLE_H_
