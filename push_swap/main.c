/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/20 15:14:41 by miflury           #+#    #+#             */
/*   Updated: 2026/03/20 15:41:51 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	error(char *msg)
{
	write(2, msg, ft_strlen(msg));
	exit(1);
}

int	main(int argc, char **argv)
{
	t_list	*sa;
	t_list	*sb;
	char	**input;
	int		i;
	t_list	*node;
	i = 0;

	if (argc < 2)
		return (0);
	if (argc > 2)
		error("Error: too much arguments.\n");
	input = ft_split(argv[1], ' ');
	while (input[i])
	{
		node = ft_lstnew(ft_atoi(input[i]));
		if (!sa)
			sa = node;
		else
			ft_lstadd_back(sa, node);
		++i;
	}


	return (0);
}
