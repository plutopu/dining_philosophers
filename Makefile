NAME = philo

SRC = main.c boiler_room.c concierge.c hotel_room.c kitchen.c timekeeping.c

OBJ = $(SRC:.c=.o)

HEADER = philo.h

FLAGS = -Wall -Wextra -Werror
SANITISE = -g -fsanitize=thread

all : $(NAME)

$(NAME) : $(OBJ)
	cc $(OBJ) -o $(NAME)

%.o : %.c $(HEADER)
	cc $(FLAGS) -c $< -o $@

sanitise : $(OBJ) $(HEADER)
	cc $(OBJ) -o $(NAME) $(SANITISE)

clean :
	rm -f $(OBJ)

fclean : clean
	rm -f $(NAME)

re : fclean all

.PHONY: all clean fclean re sanitise