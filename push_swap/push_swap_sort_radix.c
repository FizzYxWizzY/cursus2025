/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_sort_radix.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 18:24:11 by miflury           #+#    #+#             */
/*   Updated: 2026/04/03 15:16:05 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	radix_sort(t_list **sa, int size)
{
	int		i;
	int		shift;
	int		sb_size;
	t_list	*sb;

	shift = 0;
	while (!is_sorted(*sa, size))
	{
		init_var(&sb, &i, &sb_size);
		while (i < size)
		{
			if (((*(int *)(*sa)->content) >> shift) & 1)
				ra(sa);
			else
				pb(sa, &sb, size, &sb_size);
			++i;
		}
		add_back(sa, sb, size - sb_size, sb_size);
		++shift;
	}
}
