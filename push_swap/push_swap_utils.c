/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 18:34:50 by miflury           #+#    #+#             */
/*   Updated: 2026/04/02 18:39:59 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	error(char *msg)
{
	write(2, msg, ft_strlen(msg));
	exit(1);
}

void free_tab(char **tab)
{
	int i;

	i = 0;
	while (tab[i])
	    free(tab[i++]);
	free(tab);
}

void	free_reel(t_list **s)
{
	t_list *tmp;
	
	tmp = *s;
	*s = (*s)->next;
	tmp->next = NULL;
	while (*s)
	{
		tmp = *s;
		*s = (*s)->next;
		free(tmp->content);
		free(tmp);
	}
}

int	is_sorted(t_list *stack, int size)
{
	int mem;
	int	i;

	i = 0;
	mem = *(int *)stack->content;
	stack = stack->next;
	while (i < size - 1)
	{
		if (mem > *(int *)stack->content)
			return (0);
		mem = *(int *)stack->content;
		stack = stack->next;
		++i;
	}
	return (1);
}

void	init_var(t_list **sb, int *i, int *sb_size)
{
	*sb = NULL;
	*i = 0;
	*sb_size = 0;
}

