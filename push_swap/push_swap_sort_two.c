/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_sort_two.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 18:18:17 by miflury           #+#    #+#             */
/*   Updated: 2026/04/02 18:19:18 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	sort_two(char **input)
{
	if (ft_atoi(input[0]) > ft_atoi(input[1]))
		return (free_tab(input), write(1, "sa\n", 3), 0);
	return (free_tab(input), 0);
}
