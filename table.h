#ifndef TABLE_H_
#define TABLE_H_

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

HASHTABLE *newTable();
void deleteTable(HASHTABLE *table);
void tableInsert(HASHTABLE *table, const char* key, const char* value);
char* tableSearch(HASHTABLE* table, const char* key);

#endif // TABLE_H_
