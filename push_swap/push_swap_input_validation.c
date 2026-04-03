/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_input_validation.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 18:42:59 by miflury           #+#    #+#             */
/*   Updated: 2026/04/03 15:28:46 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_int_list(char **input)
{
	int	i;

	i = 0;
	while (input[i])
	{
		if (ft_atoi(input[i]) != ft_atol(input[i]))
			return (-1);
		++i;
	}
	return (i);
}

int	is_valid_input_str(char *input)
{
	int	i;

	i = 0;
	while (input[i])
	{
		if (input[i] < '0' || input[i] > '9')
			if (input[i] != ' ' && input[i] != '-')
				return (0);
		if (input[i] == '-' && i)
			if (input[i - 1] != ' ')
				return (0);
		++i;
	}
	return (1);
}

int	has_duplicate(char **input)
{
	int	i;
	int	j;
	int	ref;

	i = 0;
	j = 0;
	while (input[i])
	{
		ref = ft_atoi(input[i]);
		j = i + 1;
		while (input[j])
		{
			if (ref == ft_atoi(input[j]))
				return (1);
			++j;
		}
		++i;
	}
	return (0);
}

void	replace_num(t_list *head, int move, int pos)
{
	while (move--)
		head = head->next;
	*(int *)head->content = pos;
}

void	normalize_list(t_list *stack, int size)
{
	int		i;
	int		n;
	int		*tab;
	t_list	*head;

	i = 0;
	head = stack;
	tab = malloc(sizeof(int) * size);
	while (i < size)
	{
		tab[i] = *(int *)stack->content;
		stack = stack->next;
		++i;
	}
	stack = head;
	n = lowest_num(tab, size);
	replace_num(stack, find_num(tab, size, n), 1);
	i = 0;
	while (i < size - 1)
	{
		n = next_lowest_num(tab, size, n);
		replace_num(stack, find_num(tab, size, n), i + 2);
		++i;
	}
	free(tab);
}
