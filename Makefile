CLIENT			= client
SERVER			= server
NAME			= $(SERVER) $(CLIENT)

CC				= cc
CFLAGS			= -Wall -Wextra -Werror
RM				= rm -f

HEADER			= minitalk.h

CLIENT_SRCS		= client.c utils.c
SERVER_SRCS		= server.c utils.c

CLIENT_OBJS		= $(CLIENT_SRCS:.c=.o)
SERVER_OBJS		= $(SERVER_SRCS:.c=.o)

all: $(NAME)

$(SERVER): $(SERVER_OBJS)
	$(CC) $(CFLAGS) $(SERVER_OBJS) -o $(SERVER)

$(CLIENT): $(CLIENT_OBJS)
	$(CC) $(CFLAGS) $(CLIENT_OBJS) -o $(CLIENT)

$(CLIENT_OBJS) $(SERVER_OBJS): $(HEADER)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:

fclean: clean

re: fclean all

.PHONY: all clean fclean re
