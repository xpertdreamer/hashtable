#ifndef TABLE_H_
#define TABLE_H_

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


#endif // TABLE_H_
