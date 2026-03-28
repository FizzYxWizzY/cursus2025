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

int is_valid_input_str(char *input)
{
	while (*input)
	{
		if (*input < '0' || *input > '9')
		    if (*input != ' ' && *input != '-' &&  *input != '+')
			    return (0);
		++input;
	}
    return (1);
}

void free_tab(char **tab)
{
	while (*tab)
	    free(*tab++);
	free(tab);
}

int	main(int argc, char **argv)
{
	t_list	*sa;
	t_list	*sb;
	char	**input;
	int		i;
	t_list	*nodea;
	
	i = 0;
	if (argc < 2)
		return (0);
	if (argc > 2)
		error("Error: too much arguments.\n");
    if (!is_valid_input_str(argv[1]))
	    error("Error: invalid char(s) in input.\n");
	input = ft_split(argv[1], ' ');
	if (!input[1])
	    return (free_tab(input), 0);
    

	while (input[i])
	{
		nodea = ft_lstnew(ft_atoi(input[i]));
		// nodeb = fr_lstnew(NULL);
		if (!sa)
		{
			sa = nodea;
			// sb = nodeb;
		}
		else
		{
			ft_lstadd_back(sa, nodea);
			// ft_lstadd_back(sb, nodeb);
		}
		++i;
	}


	return (0);
}
