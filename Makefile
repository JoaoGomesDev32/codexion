NAME = codexion
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
INC = includes/codexion.h

SRC = src/main.c src/parse.c src/errors.c \
      src/heap.c src/heap_utils.c src/time.c \
	  src/init.c src/cleanup.c
OBJ = $(SRC:src/%.c=obj/%.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

obj/%.o: src/%.c $(INC)
	@mkdir -p obj
	$(CC) $(CFLAGS) -Iincludes -c $< -o $@

clean:
	rm -rf obj

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re