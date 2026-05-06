#include "htable.h"

int    hash(char *key, int capacity)
{
    unsigned long    h;
    int              i;

    if (!key)
        return (-1);
    h = 5381;
    i = 0;
    while (key[i])
    {
        h = h * 33 + key[i];
        i++;
    }
    return (h % capacity);
}

t_htable    *create_table(int capacity)
{
    t_htable    *table;
    int         i;

    if (capacity <= 0)
        return (NULL);
    table = malloc(sizeof(t_htable));
    if (!table)
        return (NULL);
    table->buckets = malloc(sizeof(t_entry *) * capacity);
    if (!table->buckets)
    {
        free(table);
        return (NULL);
    }
    i = 0;
    while (i < capacity)
    {
        table->buckets[i] = NULL;
        i++;
    }
    table->size = 0;
    table->capacity = capacity;
    table->hash = hash;
    return (table);
}

void    destroy_table(t_htable *table, void (*del)(void *))
{
    t_entry    *current;
    t_entry    *next;
    int        i;

    if (!table)
        return ;
    i = 0;
    while (i < table->capacity)
    {
        current = table->buckets[i];
        while (current)
        {
            next = current->next;
            if (del)
                del(current->value);
            free(current->key);
            free(current);
            current = next;
        }
        i++;
    }
    free(table->buckets);
    free(table);
}

static t_entry    *create_entry(char *key, void *value)
{
    t_entry    *entry;

    entry = malloc(sizeof(t_entry));
    if (!entry)
        return (NULL);
    entry->key = ft_strdup(key);
    if (!entry->key)
    {
        free(entry);
        return (NULL);
    }
    entry->value = value;
    entry->next = NULL;
    return (entry);
}

t_boolean    insert(t_htable *table, char *key, void *value)
{
    t_entry    *entry;
    t_entry    *current;
    int        index;

    if (!table || !key || !value)
        return (false);
    index = table->hash(key, table->capacity);
    current = table->buckets[index];
    while (current)
    {
        if (ft_strncmp(current->key, key, ft_strlen(key) + 1) == 0)
        {
            current->value = value;
            return (true);
        }
        current = current->next;
    }
    entry = create_entry(key, value);
    if (!entry)
        return (false);
    entry->next = table->buckets[index];
    table->buckets[index] = entry;
    table->size++;
    return (true);
}

void    *search(t_htable *table, char *key)
{
    t_entry    *current;
    int        index;

    if (!table || !key)
        return (NULL);
    index = table->hash(key, table->capacity);
    current = table->buckets[index];
    while (current)
    {
        if (ft_strncmp(current->key, key, ft_strlen(key) + 1) == 0)
            return (current->value);
        current = current->next;
    }
    return (NULL);
}

t_boolean    delete(t_htable *table, char *key, void (*del)(void *))
{
    t_entry    *current;
    t_entry    *prev;
    int        index;

    if (!table || !key)
        return (false);
    index = table->hash(key, table->capacity);
    current = table->buckets[index];
    prev = NULL;
    while (current)
    {
        if (ft_strncmp(current->key, key, ft_strlen(key) + 1) == 0)
        {
            if (prev)
                prev->next = current->next;
            else
                table->buckets[index] = current->next;
            if (del)
                del(current->value);
            free(current->key);
            free(current);
            table->size--;
            return (true);
        }
        prev = current;
        current = current->next;
    }
    return (false);
}

void    print_table(t_htable *table, void (*print)(void *))
{
    t_entry    *current;
    int        i;

    if (!table || !print)
        return ;
    i = 0;
    while (i < table->capacity)
    {
        ft_printf("[%d]", i);
        current = table->buckets[i];
        if (!current)
            ft_printf(" empty");
        while (current)
        {
            ft_printf(" → %s: ", current->key);
            print(current->value);
            current = current->next;
        }
        ft_printf("\n");
        i++;
    }
}