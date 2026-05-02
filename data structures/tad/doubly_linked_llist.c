#include "doubly_linked_list.h"

node *create_node(void *value)
{
    if(!value)
        return (NULL);
    node *new_node;
    new_node = malloc(sizeof( struct node));
    if(!new_node)
        return (NULL);
    new_node->value = value;
    new_node->next = NULL;
    new_node->prev = NULL;
    return(new_node);
}

doubly_linked_list *create_list(void){

    doubly_linked_list *dll;

    dll = malloc(sizeof(struct doubly_linked_list));
    if(!dll)
        return (NULL);
    dll->head = NULL;
    dll->tail = NULL;
    dll->length = 0;
    
    return(dll);
}

void print_dll(doubly_linked_list *dll, void(*print)(void *))
{
    node *current;

    current = dll->head;
    while(current)
    {
        print(current->value);
        current = current->next;
    }
}

void print_all_dll(doubly_linked_list *dll, void(*print)(void *))
{
    node *current;
    if(dll->length == 0)
    {
        ft_printf("Head: null\n");
        ft_printf("Tail: null\n");
    }
    else
    {
        ft_printf("Head: \n");
        print(dll->head->value);
        ft_printf("Tail: \n");
        print(dll->tail->value);
    }
    ft_printf("Length: %d\n ", dll->length);
    ft_printf("\nDoubly Linked List: ");
    if(dll->length == 0)
        ft_printf("empty");
    else
        print_dll(dll, print);
}

void destroy_dll(doubly_linked_list *dll, void(*del)(void *))
{
    node *current;
    node *next;

    if(!dll)
        return ;
    current = dll->head;
    while(current)
    {
        next = current->next;
        if(del)
            del(current->value);
        free(current);
        current = next;
    }
    free(dll);
}

void clear_nodes(doubly_linked_list *dll, void(*del)(void *))
{
    node *current;
    node *next;

    if(!dll)
        return ;
    current = dll->head;
    while(current)
    {
        next = current->next;
        if(del)
            del(current->value);
        free(current);
        current = next;
    }
    dll->head = NULL;
    dll->tail = NULL;
    dll->length = 0;
}

void *get_head(doubly_linked_list *dll)
{
    return(dll->head);
}

void *get_tail(doubly_linked_list *dll)
{
    return (dll->tail);
}
int get_int(doubly_linked_list *dll)
{
    return(dll->length);
}
void append(doubly_linked_list *dll, void *value)
{
    node *new_node;
    
    new_node = create_node(value);
    if(!new_node)
        return ;
    if(dll->length == 0)
    {
        dll->head = new_node;
        dll->tail = new_node;
    }
    else
    {
        dll->tail->next = new_node;
        new_node->prev = dll->tail;
    }
    dll->tail = new_node;
    dll->length++;
}

node *remove_last(doubly_linked_list *dll)
{
    if(dll->length == 0)
        return (NULL);
    node *temp;
    temp = dll->tail;
    if(dll->length == 1)
    {
        dll->head = NULL;
        dll->tail = NULL;
    }
    else
    {
        dll->tail = dll->tail->prev;
        dll->tail->next = NULL;
        temp->prev = NULL;
    }
    dll->length--;
    return (temp);
}

node *remove_first(doubly_linked_list *dll)
{
    if(dll->length == 0)
        return (NULL);
    node *temp;
    temp = dll->head;
    if(dll->length == 1)
    {
        dll->head = NULL;
        dll->tail = NULL;
    }
    else
    {
        dll->head = dll->head->next;
        dll->head->prev = NULL;
        temp->next = NULL;
    }
    dll->length--;
    return(temp);
}

node *get(doubly_linked_list *dll, int index)
{
    if(index < 0 || index >= dll->length)
        return (NULL);
    node *temp;

    temp = dll->head;
    if(index < dll->length / 2)
    {
        int i = 0;
        while(i < index)
        {
            temp = temp->next;
            i++;
        }
    }
    else
    {
        temp = dll->tail;
        int i = dll->length - 1;
        while(i > index)
        {
            temp = temp->prev;
            i--;
        }
    }
    return (temp);
}

t_boolean set(doubly_linked_list *dll, int index, void *new_value, void(*del)(void *))
{
    if(index < 0 || index > dll->length)
        return (false);
    node *temp;

    temp = get(dll, index);
    if(!temp)
        return (false);
    if(del)
        del(temp->value);
    temp->value = new_value;
    return (true);
}

t_boolean insert(doubly_linked_list *dll, int index, void *value)
{
    if(index < 0 || index > dll->length)
        return (false);
    if(index == 0)
    {
        prepend(dll, value);
        return (true);
    }
    if(index == dll->length)
    {
        append(dll, value);
        return (true);
    }
    node *new_node;
    node *before;
    node *after;

    new_node = create_node(value);
    if(!new_node)
        return (false);
    before = get(dll, index - 1);
    after = before->next;
    new_node->prev = before;
    new_node->next = after;
    before->next = new_node;
    after->prev = new_node;
    dll->length++;
    return (true);
}

node *remove(doubly_linked_list *dll, int index)
{
    if(index < 0 || index >= dll->length)
        return (NULL);
    if(index == 0)
        return(remove_first(dll));
    if(index == dll->length - 1)
        return (remove_last(dll));
    node *temp;

    temp = get(dll, index);
    temp->next->prev = temp->prev;
    temp->prev->next = temp->next;
    temp->next = NULL;
    temp->prev = NULL;

    dll->length--;
    return (temp);
}

