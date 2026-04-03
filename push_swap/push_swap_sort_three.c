/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_sort_three.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 18:20:40 by miflury           #+#    #+#             */
/*   Updated: 2026/04/03 15:19:14 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	sort_three(char **input)
{
	if (ft_atoi(input[0]) < ft_atoi(input[1])
		&& ft_atoi(input[1]) < ft_atoi(input[2]))
		return (free_tab(input), 0);
	if (ft_atoi(input[0]) < ft_atoi(input[1])
		&& ft_atoi(input[0]) > ft_atoi(input[2]))
		return (free_tab(input), write(1, "rra\n", 4), 0);
	if (ft_atoi(input[0]) > ft_atoi(input[2])
		&& ft_atoi(input[1]) < ft_atoi(input[2]))
		return (free_tab(input), write(1, "ra\n", 3), 0);
	if (ft_atoi(input[0]) < ft_atoi(input[1])
		&& ft_atoi(input[1]) > ft_atoi(input[2]))
		return (free_tab(input), write(1, "sa\nra\n", 6), 0);
	if (ft_atoi(input[0]) > ft_atoi(input[1])
		&& ft_atoi(input[1]) < ft_atoi(input[2]))
		return (free_tab(input), write(1, "sa\n", 3), 0);
	if (ft_atoi(input[0]) > ft_atoi(input[1])
		&& ft_atoi(input[1]) > ft_atoi(input[2]))
		return (free_tab(input), write(1, "sa\nrra\n", 7), 0);
	return (0);
}
