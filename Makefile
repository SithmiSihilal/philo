NAME = philo

CC = gcc
CFLAGS = -Wall -Wextra -Werror -pthread -g

SRCS = \
	main.c \
	init.c \
	init2.c \
	utilits.c \
	philo_utils.c \
	philo_routine.c \
	mutex_utils.c

OBJS = $(SRCS:.c=.o)

INCLUDES = philo.h


GREEN = \033[0;32m
RESET = \033[0m

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "$(GREEN)✔ philo compiled$(RESET)"

%.o: %.c $(INCLUDES)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
