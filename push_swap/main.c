/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/20 15:14:41 by miflury           #+#    #+#             */
/*   Updated: 2026/04/02 19:29:48 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"


int	make_reel(char **input, t_list **sa)
{
	int		i;
	int		*num;
	t_list	*node;;

	i = 0;
	while (input[i])
	{
		num = malloc(sizeof(int));
		*num = ft_atoi(input[i]);
		node = ft_lstnew(num);
		if (!*sa)
			*sa = node;
		else
			ft_lstadd_back(sa, node);
		++i;
	}
	free_tab(input);
	ft_lstlast(*sa)->next = *sa;
	normalize_list(*sa, i);
	return (i);
}

void	argc_check(int argc, char **argv)
{
	if (argc < 2 || !argv[1][0])
		exit(0);
	if (argc > 2)
		error("Error: too much arguments.\n");
}

int	main(int argc, char **argv)
{
	t_list	*sa;
	char	**input;
	int		i;
	
	sa = NULL;
	i = 0;
	argc_check(argc, argv);
    if (!is_valid_input_str(argv[1]))
	    error("Error: invalid char in input.\n");
	input = ft_split(argv[1], ' ');
	if (is_int_list(input) < 1)
		return (free_tab(input), error("Error: int overflow.\n"), 0);
	if (has_duplicate(input))
		return (free_tab(input), error("Error: duplicated number.\n"), 0);
	if (!input[1])
	    return (free_tab(input), 0);
	if (!input[2])
		return (sort_two(input));
	if (!input[3])
		return (sort_three(input));
	i = make_reel(input, &sa);
	if (i == 5)
		return (sort_five(&sa), free_reel(&sa), 0);
	return (radix_sort(&sa, i), free_reel(&sa), 0);
}
