/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_find_lowest.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 18:50:02 by miflury           #+#    #+#             */
/*   Updated: 2026/04/02 18:52:54 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	lowest_num(int tab[], int size)
{
	int	i;
	int low;

	i = 1;
	low = tab[0];
	while (i < size)
	{
		if (low > tab[i])
			low = tab[i];
		++i;
	}
	return (low);
}

int	next_lowest_num(int tab[], int size, int last)
{
	int	i;
	int low;

	i = 0;
	low = INT_MAX;
	while (i < size)
	{
		if (tab[i] > last)
		{
			if (low >= tab[i])
				low = tab[i];
		}
		++i;
	}
	return (low);
}

int	find_num(int tab[], int size, int num)
{
	int i;

	i = 0;
	while (i < size)
	{
		if (tab[i] == num)
			return (i);
		++i;
	}
	return (-1);
}

char	**stack_to_list(t_list *sa)
{
	char	**input;

	input = malloc(sizeof(char *) * 4);
	if (!input)
		error("Error: malloc failed.\n");
	input[0] = ft_itoa(*(int *)sa->content);
	input[1] = ft_itoa(*(int *)sa->next->content);
	input[2] = ft_itoa(*(int *)sa->next->next->content);
	input[3] = NULL;
	return (input);
}
