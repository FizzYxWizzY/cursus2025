/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_sort_five.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 18:27:47 by miflury           #+#    #+#             */
/*   Updated: 2026/04/03 15:15:46 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	sort_five(t_list **sa)
{
	t_list	*sb;
	int		sb_size;
	char	**input;

	sb = NULL;
	sb_size = 0;
	if (!is_sorted(*sa, 5))
	{
		while (*(int *)(*sa)->content != 1 && *(int *)(*sa)->content != 2)
			ra(sa);
		pb(sa, &sb, 5, &sb_size);
		while (*(int *)(*sa)->content != 1 && *(int *)(*sa)->content != 2)
			ra(sa);
		pb(sa, &sb, 5, &sb_size);
		input = stack_to_list(*sa);
		sort_three(input);
		if (*(int *)sb->content > *(int *)sb->next->content)
			write(1, "pa\npa\n", 6);
		else
			write(1, "sb\npa\npa\n", 9);
		return (free(sb->next->content), free(sb->next), free(sb->content),
			free(sb), 0);
	}
	return (0);
}
