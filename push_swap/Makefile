# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/01 13:34:53 by miflury           #+#    #+#              #
#    Updated: 2026/04/02 18:53:44 by miflury          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap
OBJ = $(SRC:.c=.o)
OBJ_BONUS = $(SRC_BONUS:.c=.o)
CC = @gcc
CFLAGS = -Wall -Werror -Wextra -g
LIBS = ./libft/libft.a

SRC = \
	push_swap_operations.c \
	push_swap_sort_two.c \
	push_swap_sort_three.c \
	push_swap_sort_five.c \
	push_swap_sort_radix.c \
	push_swap_input_validation.c \
	push_swap_find_lowest.c \
	push_swap_utils.c \
	main.c \
	
	

SRC_BONUS = \
	

all : $(NAME)

$(NAME) : $(OBJ)
	@make bonus -C libft/
	@echo Compiling ...
	@$(CC) $(OBJ) $(CFLAGS) $(LIBS) -o $(NAME)

bonus : $(OBJ) $(OBJ_BONUS)
	@$(CC) $(OBJ) $(OBJ_BONUS) $(CFLAGS) $(CPPFLAGS) $(LIBS) -o $(NAME)

%.o : %.c
	@echo Creating objects files $<
	@$(CC) $(CFLAGS) $(CPPFLAGS)-o $@ -c $<

clean :
	@echo Deleting objects files
	@make clean -C libft/
	@rm -f $(OBJ) $(OBJ_BONUS)

fclean : clean
	@echo Deleting others files
	@make fclean -C libft/
	@rm -f $(NAME)

re : fclean all

.PHONY : clean fclean re