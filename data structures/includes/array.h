#ifndef ARRAY_H
#define ARRAY_H

#include <stddef.h>
#include <stdlib.h>

typedef enum e_boll
{
    false,
    true
} t_boolean;

typedef struct array
{
    void *values;
    int size;
    int length;
    size_t element_size;

} t_array;

void	*ft_memcpy(void *dest, const void *src, size_t n);
void	*ft_memmove(void *dest, const void *src, size_t n)


#endif