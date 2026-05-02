#include "array.h"
#define ARRAY_INITIAL_CAPACITY 8 

t_array *array_create(size_t element_size)
{

    t_array *new_array;
    
    if(element_size == 0)
        return (NULL);
    new_array = malloc(sizeof(t_array));
    if(!new_array)
        return (NULL);
    new_array->values = malloc(element_size * ARRAY_INITIAL_CAPACITY);
    if(!new_array->values)
    {
        free(new_array);
        return(NULL);
    }
    new_array->size = ARRAY_INITIAL_CAPACITY;
    new_array->length = 0;
    new_array->element_size = element_size;
    return(new_array);
}

void array_destroy(t_array *array, void (*free_fn)(void *))
{
    size_t i;
    if(!array)
        return ;
    if(free_fn)
    {
        i = 0;
        while(i < array->length)
        {
            free_fn((char *)array->values + (i * array->element_size));
            i++;
        }
    }
    free(array->values);
    free(array);
}

static int array_resize(t_array *array, szie_t new_size)
{
    void *new_value;

    if(!array || new_size == 0)
        return (0);
    new_value = malloc(new_value * array->size);
    if(!new_value)
        return (0);
    if(array->values)
    {
        ft_memcpy(new_value, 
            array->values, 
            array->length * array->element_size);
        free(array->values);
    }
    array->values = new_value;
    array->size = new_size;
    return (1);
}

static void *array_at(t_array *array, size_t index)
{
    return ((char *)array->values + (index * array->element_size));
}

int array_push_back(t_array *array, void *element)
{
    size_t new_size;
    if(!array)
        return (0);
    if(array->length == array->size)
    {
        new_size = array->size * 2;
        if(!array_resize(array, new_size))
            return (0);
    }
    ft_memcpy(
        array_at(array, array->length),
        element,
        array->element_size   
    );

    array->length++;
    return (1);
}

void *array_get(t_array *array, size_t index)
{
    if(!array)
        return (NULL);
    if(index >= array->length)
        return (NULL);
    return (array_at(array, index));
}

void array_set(t_array *array, void *value, size_t index)
{
    void *dest;

    if(!array || !value)
        return ;
    if(index >= array->length)
        return ;
    dest = array_at(array, index);
    ft_memcpy(dest, value, array->element_size);
}

int array_pop_back(t_array *array, void *out_value)
{
    void *src;
    if(!array)
        return (0);
    if(array->length == 0)
        return (0);
    src = (char *)array->values 
    + ((array->length - 1) * array->element_size);

    if(out_value)
        ft_memcpy(out_value, src, array->element_size);
    
    array->length--;
    return (1);
}

int array_insert(t_array *array, size_t index, void *value)
{
    void *dest;
    void *src;
    size_t bytes_to_move;
    size_t new_size;

    if(!array || !value)
        return (0);
    if(index > array->length)
        return (0);
    if(array->length == array->size)
    {
        new_size = array->size
    }
}

int array_remove(t_array *array, size_t index, void *out_value)
{
    void *src;
    void *dest;
    size_t bytes_to_move;

    if(!array)
        return (0);
    if(index >= array->length)
        return (0);
    src = (char *)array->values + (index * array->element_size);

    if(out_value)
        ft_memcpy(out_value, src, array->element_size);
    dest = src;
    src = (char *)array->values + ((index + 1) * array->element_size);
    bytes_to_move = (array->length - index - 1) * array->element_size;

    ft_memmove(dest, src, bytes_to_move);

    array->length--;
    return (1);
}

void array_clear(t_array *array, void(*free_fn)(void *))
{

    size_t i;

    if(!array)
        return ;
    if(free_fn)
    {
        i = 0;
        while(i < array->length)
        {
            free_fn(
                (char *)array->values
                + (i * array->element_size)
            );
            i++;
        }
    }
    array->length = 0;
}

size_t array_size(t_array *array)
{
    if(!array)
        return (0);
    return (array->length);
}

size_t array_capacity(t_array *array)
{
    if(!array)
        return (0);
    return (array->size);
}

t_boolean array_is_empty(t_array *array)
{
    if(!array)
        return (true);
    return (array->length == 0);
}

int array_reserve(t_array *array, size_t new_capacity)
{
    if(!array)
        return (0);
    if(new_capacity <= array->size)
        return (1);
    return (array_resize(array, new_capacity));
}

int array_shrink_to_fit(t_array *array)
{
    if(!array)
        return (0);
    if(array->size == array->length)
        return (1);
    if(array->length == 0)
        return (array_resize(array, 1));
    return (array_resize(array, array->length));
}

void array_foreach(t_array *array, void (*fn)(void *))
{
    size_t i;

    if(!array || !fn)
        return ;
    i = 0;
    while(i < array->length)
    {
        fn(array_get(array, i));
        i++;
    }
}