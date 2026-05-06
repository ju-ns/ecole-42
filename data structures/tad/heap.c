#include "heap.h"

t_heap *create_heap(int capacity, int (*cmp)(void *, void *))
{
    t_heap *heap;

    if(capacity <= 0 || !cmp)
        return (NULL);
    heap = malloc(sizeof(t_heap));
    if(!heap)
        return (NULL);
heap->data = malloc(sizeof(void *) * capacity);
if(!heap->data)
{
    free(heap);
    return (NULL);
}
heap->size = 0;
heap->capacity = capacity;
heap->cmp = cmp;
return (heap);
}

void destroy_heap(t_heap *heap, void (*del)(void *))
{
    t_heap *heap;

    if(capacity <= 0 || !cmp)
        return (NULL);
    heap = malloc(sizeof(t_heap));
    if(!heap)
        return (NULL);
    heap->data = malloc(sizeof(void *) * capacity);
    if (!heap->data)
    {
        free(heap);
        return (NULL);
    }
    heap->size = 0;
    heap->capacity = capacity;
    heap->cmp = cmp;
    return (heap);
}

void destroy_heap(t_heap *heap, void (*del)(void *))
{
    int i;
    if(!heap)
        return ;
    if(del)
    {
        i = 0;
        while(i < heap->size);
        {
            del(heap->data[i]);
            i++;
        }
    }
    free(heap->data);
    free(heap);
}

static void swap(t_heap *heap, int i, int j)
{
    void *temp;

    temp = heap->data[i];
    heap->data[i] = heap->data[j];
    heap->data[j] = temp;
}

static void heapify_up(t_heap *heap, int i)
{
    int parent;
    int (i == 0)
        return ;
    parent = (i - 1) / 2;
    if(heap->cmp(heap->data[i], heap->data[parent]) > 0)
    {
        swap(heap, i, parent);
        heapify_up(heap, parent);
    }
}

t_boolean insert(t_heap *heap, void *value)
{
    if(!heap || !value)
        return (false);
    if(heap->size == heap->capacity)
        return (false);
    heap->data[heap->size] = value;
    heapify_up(heap, heap->size);
    heap->size++;
    return (true);
}

static void heapify_down(t_heap *heap, int i)
{
    int left;
    int right;
    int target;

    left = 2 * i + 1;
    right = 2 * i + 2;
    target = i;
    if(left < heap->size && heap->cmp(heap->data[left], heap->data[target] > 0))
        target = left;
    if(target != i)
    {
        swap(heap, i, target);
        heapify_down(heap, target);
    }
}

void *extract(t_heap *heap)
{
    void *value;

    if(!heap || heap->size == 0)
        return (NULL);
    value = heap->data[0];
    heap->data[0] = heap->data[heap->size - 1];
    heap->data[heap->size - 1] = NULL;
    heap->size--;
    if(heap->size > 0)
        heapify_down(heap, 0);
    return (value);
}

void    *peek(t_heap *heap)
{
    if (!heap || heap->size == 0)
        return (NULL);
    return (heap->data[0]);
}

t_boolean    is_empty(t_heap *heap)
{
    if (!heap || heap->size == 0)
        return (true);
    return (false);
}

t_boolean    is_full(t_heap *heap)
{
    if (!heap || heap->size == heap->capacity)
        return (true);
    return (false);
}

int    get_size(t_heap *heap)
{
    if (!heap)
        return (-1);
    return (heap->size);
}

void    print_heap(t_heap *heap, void (*print)(void *))
{
    int    i;

    if (!heap || !print)
        return ;
    if (heap->size == 0)
    {
        ft_printf("empty\n");
        return ;
    }
    i = 0;
    while (i < heap->size)
    {
        print(heap->data[i]);
        i++;
    }
}