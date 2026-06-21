#include "table.h"
#include "stdlib.h"
#include "string.h"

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
