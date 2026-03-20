# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/01 13:34:53 by miflury           #+#    #+#              #
#    Updated: 2026/03/20 12:18:00 by miflury          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = pipex
OBJ = $(SRC:.c=.o)
OBJ_BONUS = $(SRC_BONUS:.c=.o)
CC = @gcc
CFLAGS = -Wall -Werror -Wextra -g
LIBS = ./libft/libft.a

SRC = \
	main.c \
	pipex_processes.c \
	pipex_utils.c \
	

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