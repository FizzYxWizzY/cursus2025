# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/01 13:34:53 by miflury           #+#    #+#              #
#    Updated: 2026/03/29 20:57:48 by miflury          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libft.a
OBJ = $(SRC:.c=.o)
OBJ_BONUS = $(SRC_BONUS:.c=.o)
CC = @gcc
CFLAGS = -Wall -Werror -Wextra

SRC = \
	ft_isalpha.c \
	ft_isdigit.c \
	ft_isalnum.c \
	ft_isascii.c \
	ft_isprint.c \
	ft_atoi.c \
	ft_atol.c \
	ft_memset.c \
	ft_bzero.c \
	ft_memcpy.c \
	ft_memcmp.c \
	ft_memmove.c \
	ft_memchr.c \
	ft_strlen.c \
	ft_strchr.c \
	ft_strrchr.c \
	ft_strncmp.c \
	ft_strnstr.c \
	ft_toupper.c \
	ft_tolower.c \
	ft_strlcat.c \
	ft_strlcpy.c \
	ft_strdup.c \
	ft_calloc.c \
	ft_substr.c \
	ft_strjoin.c \
	ft_strtrim.c \
	ft_split.c \
	ft_striteri.c \
	ft_strmapi.c \
	ft_itoa.c \
	ft_putchar_fd.c \
	ft_putstr_fd.c \
	ft_putendl_fd.c \
	ft_putnbr_fd.c \

SRC_BONUS = \
	ft_lstnew_bonus.c \
	ft_lstadd_front_bonus.c \
	ft_lstadd_back_bonus.c \
	ft_lstlast_bonus.c \
	ft_lstsize_bonus.c \
	ft_lstdelone_bonus.c \
	ft_lstiter_bonus.c \
	ft_lstclear_bonus.c \
	ft_lstmap_bonus.c \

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