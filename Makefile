NAME        = philo

CC          = cc
CFLAGS      = -Wall -Wextra -Werror -pthread

SRC_DIR     = src
INC_DIR     = include

IFLAGS      = -I $(INC_DIR)

SRC         = $(SRC_DIR)/main.c \
              $(SRC_DIR)/simulation.c \
              $(SRC_DIR)/routine.c \
              $(SRC_DIR)/monitor.c \
              $(SRC_DIR)/utils.c \
              $(SRC_DIR)/str_utils.c

OBJ         = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.c $(INC_DIR)/philo.h
	$(CC) $(CFLAGS) $(IFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
