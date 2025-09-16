NAME_SERVER = server
NAME_CLIENT = client

CC = gcc
CFLAGS = -Wall -Wextra -Werror
SRC_SERVER = server.c
SRC_CLIENT = client.c
OBJ_SERVER = $(SRC_SERVER:.c=.o)
OBJ_CLIENT = $(SRC_CLIENT:.c=.o)

all: $(NAME_SERVER) $(NAME_CLIENT)

$(NAME_SERVER): $(OBJ_SERVER) libft
	$(CC) $(CFLAGS) -o $@ $(OBJ_SERVER) -Llibft -lft

$(NAME_CLIENT): $(OBJ_CLIENT) libft
	$(CC) $(CFLAGS) -o $@ $(OBJ_CLIENT) -Llibft -lft

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

libft:
	make -C libft

clean:
	rm -f $(OBJ_SERVER) $(OBJ_CLIENT)
	make -C libft clean

fclean: clean
	rm -f $(NAME_SERVER) $(NAME_CLIENT) libft/libft.a

re: fclean all

.PHONY: all clean fclean re libft
