#include "queue.h"

t_queue *create_queue(int capacity)
{
    t_queue *queue;

    if(capacity <= 0)
        return (NULL);
    queue = malloc(sizeof(t_queue));
    if(!queue)
        return (NULL);
    queue->data = malloc(sizeof(void *) * capacity);
    if(!queue->data)
    {
        free(queue);
        return (NULL);
    }
    queue->front = 0;
    queue->back = 0;
    queue->size = 0;
    queue->capacity = capacity;
    return (queue);
}

void destroy_queue(t_queue *queue, void (*del)(void *))
{
    int i;
    
    if(!queue)
        return ;
    if(del)
    {
        i = 0;
        while(i < queue->size)
        {
            del(queue->data[(queue->front + i)   % queue->capacity]);
            i++;
        }
    }
    free(queue->data);
    free(queue);
}

void clear_queue(t_queue *queue, void(*del)(void *))
{
    int i;
    if(!queue)
        return ;
    if(del)
    {
        i = 0;
        while(i < queue->size)
        {
            del(queue->data[(queue->front + i) % queue->capacity]);
            i++;
        }
    }
    queue->front = 0;
    queue->back = 0;
    queue->size = 0;
}

t_boolean enqueue(t_queue *queue, void *value)
{
    if(!queue || !value)
        return (false);
    if(queue->size == queue->capacity)
        return (false);
    queue->data[queue->back] = value;
    queue->back = (queue->back + 1) % queue->capacity;
    queue->size++;
    return (true);
}

void *dequeue(t_queue *queue)
{
    void *value;

    if(!queue || queue->size == 0)
        return (NULL);
    value = queue->data[queue->front];
    queue->data[queue->front] = NULL;
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;
    return (value);
}

void *peek(t_queue *queue)
{
    if(!queue || queue->size == 0)
        return (NULL);
    return (queue->data[queue->front]);
}

t_boolean is_empty(t_queue *queue)
{
    if(!queue || queue->size == 0)
        return (true);
    return (false);
}

int get_size(t_queue *queue)
{
    if(!queue)
        return (-1);
    return (queue->capacity);
}

void print_queue(t_queue *queue, void (*print)(void *))
{
    int i;
    if(!queue || !print)
        return ; 
    i = 0;
    while(i <queue->size)
    {
        print(queue->data[(queue->front + i) % queue->capacity]);
        i++;
    }
}

void print_all_queue(t_queue *queue, void (*print)(void *))
{
    if(!queue || !print)
        return ;
    if(queue->size == 0)
    {
        ft_printf("Front: null\n");
        ft_printf("Back: null\n");
    }
    else
    {
        ft_printf("Front: ");
        print(queue->data[queue->front]);
        ft_printf("\nBack: ");
        print(queue->data[queue->back - 1 + queue->capacity] % queue->capacity);
        ft_printf("\n");
    }
    ft_printf("Size: %d\n", queue->size);
    ft_printf("Capacity: %d\n", queue->capacity);
    ft_printf("\nQueue: ");
    if(queue->size == 0)
        ft_printf("empty\n");
    else
        print_queue(queue, print);
}
