#include "linked_list.h"


node *create_node(void *data)
{
    if(!data)
        return (NULL);
    node *new_node;
    new_node = malloc(sizeof(struct node));
    if(!new_node)
        return (NULL);
    new_node->data = data;
    new_node->next = NULL;
    return (new_node);
}

linked_list *create_list(void)
{
    linked_list *new_list;
    new_list = malloc(sizeof(linked_list)); 
    
    if(!new_list)
        return (NULL);
    new_list->head = NULL;
    new_list->tail = NULL;
    new_list->length = 0;
    return (new_list);
}

void destroy_list(linked_list *list, void(*del)(void *))
{
    node *current;
    node *next;
    
    if(!list)
        return ;
    current = list->head;
    while(current)
    {
        next = current->next;
        if(del)
            del(current->data);
        free(current);
        current = next;
    }
    free(list);
}

void clear_nodes(linked_list *list, void(*del)(void *))
{
    node *current;
    node *next;
    
    if(!list)
        return ;
    current = list->head;
    while(current)
    {
        next = current->next;
        if(del)
            del(current->data);
        free(current);
        current = next;
    }
    list->head = NULL;
    list->tail = NULL;
    list->length = 0;
}

node *get_head(linked_list *list)
{
    return(list->head);
}

node *get_tail(linked_list *list)
{
    return(list->tail);
}

int get_length(linked_list *list)
{
    return(list->length);
}

void print_list(linked_list *list, void(*print)(void *))
{
    node *temp;
    
    temp = list->head;
    while(temp)
    {
        print(temp->data);
        temp = temp->next;
    }
}

void print_all(linked_list *list, void(*print)(void *))
{
    if(list->length == 0)
    {
        ft_printf("Head: null\n");
        ft_printf("Tail: null\n");
    }
    else{
        ft_printf("Head\n: ");
        print(list->head->data);
        ft_printf("Tail\n: ");
        print(list->tail->data);
    }
    ft_printf("Length: %d\n ", list->length);
    ft_printf("\nLinked List: ");
    if(list->length == 0)
        ft_printf("empty");
    else
        print_list(list, print);
}


void append(linked_list *list, void *data)
{
    node *new_node;
    
    new_node = create_node(data);
    if(!new_node)
        return ;    
    if(list->length == 0)
        list->head = new_node;
    else
        list->tail->next = new_node;
    list->tail = new_node;
    list->length++;
}

node *remove_last(linked_list *list)
{
    node *temp;
    node *prev;
    if(list->length == 0)
        return (NULL);
    if(list->length == 1)
    {
        temp = list->head;
        list->head = NULL;
        list->tail = NULL;
        list->length = 0;
        temp->next = NULL;
        return(temp);
    }

    prev = list->head;
    while(prev->next != list->tail)
        prev = prev->next;
    temp = list->tail;
    prev->next = NULL;
    list->tail = prev;
    list->length--;
    return(temp);
}

void prepend(linked_list *list, void *data)
{
    node *new_node;

    new_node = create_node(data);
    if(!new_node)
        return ;
    if(list->length == 0)
    {
        list->head = new_node;
        list->tail = new_node;
    }
    else
    {
        new_node->next = list->head;
        list->head = new_node;
    }
    list->length++;
}

node *remove_first(linked_list *list)
{
    node *temp;
    
    if(list->length == 0)
        return (NULL);
    temp = list->head;
    list->head = list->head->next;
    temp->next = NULL;
    list->length--;
    if(list->length == 0)
        list->tail = NULL;
    return (temp);
}

node *get(linked_list *list, int index)
{
    node *temp;
    int i;
    if(index < 0 || index >= list->length)
        return (NULL);
    temp = list->head;
    i = 0;
    while(i < index)
    {
        temp = temp->next;
        i++;
    }
    return (temp);
}

t_boolean set(linked_list *list, int index, void *data, void (*del)(void *))
{
    node *temp;

    temp = get(list, index);
    if(!temp)
        return (false);
    if(del)
        del(temp->data);
    temp->data = data;
    return (true);
}

t_boolean insert(int index, void *data, linked_list *list)
{
    if(index < 0 || index > list->length)
        return (false);
    if(index == 0)
    {
        prepend(list, data);
        return (true);
    }
    if(index == list->length)
    {
        append(list, data);
        return (true);
    }
    node *new_node;
    node *temp;

    new_node = create_node(data);
    if(!new_node)
        return (false);
    temp = get(list, index - 1);
    new_node->next = temp->next;
    temp->next = new_node;
    list->length++;
    return (true);
}

node *remove(int index, linked_list *list)
{
    node *prev;
    node *temp;

    if(index < 0 || index >= list->length)
        return (NULL);
    if(index == 0)
        return (remove_first(list));
    if(index == list->length - 1)
        return(remove_last(list));
    prev = get(list, index - 1);
    temp = prev->next;
    prev->next = temp->next;
    temp->next = NULL;
    list->length--;
    return (temp);
}
