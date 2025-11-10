# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/12 20:11:13 by miflury           #+#    #+#              #
#    Updated: 2025/11/09 13:39:18 by miflury          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libftprintf.a
OBJ = $(SRC:.c=.o)
CC = @gcc
CFLAGS = -Wall -Werror -Wextra

SRC =	srcs/ft_printf.c \
		srcs/ft_print_csp.c \
		srcs/ft_print_diuxx.c \
		
all : $(NAME)

$(NAME) : $(OBJ)
	@echo Creating static library
	@ar rcs $(NAME) $(OBJ)

%.o : %.c
	@echo Creating objets files $<
	@$(CC) -o $@ -c $< $(CFLAGS)

clean :
	@echo Deleting objets files
	@rm -f $(OBJ)

fclean : clean
	@echo Deleting others files
	@rm -f $(NAME)

re : fclean all

.PHONY : clean fclean re