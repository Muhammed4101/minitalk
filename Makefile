CLIENT			= client
SERVER			= server
CLIENT_BONUS	= client_bonus
SERVER_BONUS	= server_bonus
NAME			= $(SERVER) $(CLIENT)

CC				= cc
CFLAGS			= -Wall -Wextra -Werror
RM				= rm -f

HEADER			= minitalk.h
HEADER_BONUS	= minitalk_bonus.h

CLIENT_SRCS		= client.c utils.c
SERVER_SRCS		= server.c utils.c
CLIENT_B_SRCS	= client_bonus.c utils_bonus.c
SERVER_B_SRCS	= server_bonus.c server_utf8_bonus.c utils_bonus.c

CLIENT_OBJS		= $(CLIENT_SRCS:.c=.o)
SERVER_OBJS		= $(SERVER_SRCS:.c=.o)
CLIENT_B_OBJS	= $(CLIENT_B_SRCS:.c=.o)
SERVER_B_OBJS	= $(SERVER_B_SRCS:.c=.o)

all: $(NAME)

$(SERVER): $(SERVER_OBJS)
	$(CC) $(CFLAGS) $(SERVER_OBJS) -o $(SERVER)

$(CLIENT): $(CLIENT_OBJS)
	$(CC) $(CFLAGS) $(CLIENT_OBJS) -o $(CLIENT)

bonus: $(SERVER_BONUS) $(CLIENT_BONUS)

$(SERVER_BONUS): $(SERVER_B_OBJS)
	$(CC) $(CFLAGS) $(SERVER_B_OBJS) -o $(SERVER_BONUS)

$(CLIENT_BONUS): $(CLIENT_B_OBJS)
	$(CC) $(CFLAGS) $(CLIENT_B_OBJS) -o $(CLIENT_BONUS)

$(CLIENT_OBJS) $(SERVER_OBJS): $(HEADER)

$(CLIENT_B_OBJS) $(SERVER_B_OBJS): $(HEADER_BONUS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(CLIENT_OBJS) $(SERVER_OBJS) $(CLIENT_B_OBJS) $(SERVER_B_OBJS)

fclean: clean
	$(RM) $(NAME) $(CLIENT_BONUS) $(SERVER_BONUS)

re: fclean all

.PHONY: all bonus clean fclean re
