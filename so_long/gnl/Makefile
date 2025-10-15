# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/01 13:34:53 by miflury           #+#    #+#              #
#    Updated: 2025/10/14 00:05:16 by miflury          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = get_next_line.a
OBJ = $(SRC:.c=.o)
OBJ_BONUS = $(SRC_BONUS:.c=.o)
CC = @gcc
CFLAGS = -Wall -Werror -Wextra

SRC = \
	get_next_line.c \
	get_next_line_utils.c \

SRC_BONUS = \
	

all : $(NAME)

$(NAME) : $(OBJ)
	@echo Creating static library
	@ar rcs $(NAME) $(OBJ)

bonus : $(OBJ) $(OBJ_BONUS)
	@ar rcs $(NAME) $(OBJ) $(OBJ_BONUS)

%.o : %.c
	@echo Creating objects files $<
	@$(CC) -o $@ -c $< $(CFLAGS)

clean :
	@echo Deleting objects files
	@rm -f $(OBJ) $(OBJ_BONUS)

fclean : clean
	@echo Deleting others files
	@rm -f $(NAME)

re : fclean all

.PHONY : clean fclean re