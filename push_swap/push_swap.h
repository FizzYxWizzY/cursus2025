/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/20 15:15:17 by miflury           #+#    #+#             */
/*   Updated: 2026/04/02 18:55:36 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <limits.h>
# include "libft/libft.h"

// push_swap_operations.c
void	ra(t_list **sa);
void	pb(t_list **sa, t_list **sb, int size, int *sb_size);
void	add_back(t_list **sa, t_list *sb, int size, int sb_size);
t_list	*del_node(t_list *stack, int size);

// push_swap_sort_two.c
int		sort_two(char **input);

// push_swap_sort_three.c
int		sort_three(char **input);

// push_swap_sort_five.c
int		sort_five(t_list **sa);

// push_swap_sort_radix.c
void	radix_sort(t_list **sa, int size);

// push_swap_input_validation.c
int		is_int_list(char **input);
int		is_valid_input_str(char *input);
int		has_duplicate(char **input);
void	replace_num(t_list *head, int move, int pos);
void	normalize_list(t_list *stack, int size);

// psuh_swap_find_lowest.c
int		lowest_num(int tab[], int size);
int		next_lowest_num(int tab[], int size, int last);
int		find_num(int tab[], int size, int num);
char	**stack_to_list(t_list *sa);

// push_swap_utils.c
void	error(char *msg);
void	free_tab(char **tab);
void	free_reel(t_list **s);
int		is_sorted(t_list *stack, int size);
void	init_var(t_list **sb, int *i, int *sb_size);




#endif