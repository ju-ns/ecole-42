NAME        = libds.a

CC          = cc
CFLAGS      = -Wall -Wextra -Werror
AR          = ar rcs

INC_DIR     = includes
TAD_DIR     = tad
PRINTF_DIR  = printf

SRCS        = $(TAD_DIR)/linked_list.c \
              $(TAD_DIR)/doubly_linked_llist.c \
              $(TAD_DIR)/stack.c \
              $(TAD_DIR)/queue.c \
              $(TAD_DIR)/bst.c \
              $(TAD_DIR)/avl.c \
              $(TAD_DIR)/heap.c \
              $(TAD_DIR)/htable.c \
              $(TAD_DIR)/array.c \
              $(TAD_DIR)/utils.c

OBJS        = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) $(NAME) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re