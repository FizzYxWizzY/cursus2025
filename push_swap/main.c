/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/20 15:14:41 by miflury           #+#    #+#             */
/*   Updated: 2026/04/02 18:53:00 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// void	error(char *msg)
// {
// 	write(2, msg, ft_strlen(msg));
// 	exit(1);
// }

// int is_valid_input_str(char *input)
// {
// 	int	i;

// 	i = 0;

// 	while (input[i])
// 	{
// 		if (input[i] < '0' || input[i] > '9')
// 		    if (input[i] != ' ' && input[i] != '-')
// 			    return (0);
// 		if (input[i] == '-' && i)
// 			if (input[i - 1] != ' ')
// 				return (0);
// 		++i;
// 	}
//     return (1);
// }

// void free_tab(char **tab)
// {
// 	int i;

// 	i = 0;
// 	while (tab[i])
// 	    free(tab[i++]);
// 	free(tab);
// }

// int	is_int_list(char **input)
// {
// 	int	i;

// 	i = 0;
// 	while (input[i])
// 	{
// 		if (ft_atoi(input[i]) < ft_atol(input[i]))
// 			return (-1);
// 		++i;
// 	}
// 	return (i);
// }

// int	has_duplicate(char **input)
// {
// 	int	i;
// 	int	j;
// 	int ref;
//
// 	i = 0;
// 	j = 0;
// 	while (input[i])
// 	{
// 		ref = ft_atoi(input[i]);
// 		j = i + 1;
// 		while (input[j])
// 		{
// 			if (ref == ft_atoi(input[j]))
// 				return (1);
// 			++j;
// 		}
// 		++i;
// 	}
// 	return (0);
// }

// 5fx

// int	sort_two(char **input)
// {
// 	if (ft_atoi(input[0]) > ft_atoi(input[1]))
// 		return (free_tab(input), write(1, "sa\n", 3), 0);
// 	return (free_tab(input), 0);
// }

// int	sort_three(char **input)
// {
// 	if (ft_atoi(input[0]) < ft_atoi(input[1]) && ft_atoi(input[1]) < ft_atoi(input[2])) // 1 2 3
// 	    return (free_tab(input), 0);
// 	if (ft_atoi(input[0]) < ft_atoi(input[1]) && ft_atoi(input[0]) > ft_atoi(input[2])) // 2 3 1
// 		return (free_tab(input), write(1, "rra\n", 4), 0);
// 	if (ft_atoi(input[0]) > ft_atoi(input[2]) && ft_atoi(input[1]) < ft_atoi(input[2])) // 3 1 2
// 		return (free_tab(input), write(1, "ra\n", 3), 0);
// 	if (ft_atoi(input[0]) < ft_atoi(input[1]) && ft_atoi(input[1]) > ft_atoi(input[2])) // 1 3 2
// 		return (free_tab(input), write(1, "sa\nra\n", 6), 0);
// 	if (ft_atoi(input[0]) > ft_atoi(input[1]) && ft_atoi(input[1]) < ft_atoi(input[2])) // 2 1 3
// 		return (free_tab(input), write(1, "sa\n", 3), 0);
// 	if (ft_atoi(input[0]) > ft_atoi(input[1]) && ft_atoi(input[1]) > ft_atoi(input[2])) // 3 2 1
// 		return (free_tab(input), write(1, "sa\nrra\n", 7), 0);
// 	return (0);
// }

// int	lowest_num(int tab[], int size)
// {
// 	int	i;
// 	int low;

// 	i = 1;
// 	low = tab[0];
// 	while (i < size)
// 	{
// 		if (low > tab[i])
// 			low = tab[i];
// 		++i;
// 	}
// 	return (low);
// }

// int	next_lowest_num(int tab[], int size, int last)
// {
// 	int	i;
// 	int low;

// 	i = 0;
// 	low = INT_MAX;
// 	while (i < size)
// 	{
// 		if (tab[i] > last)
// 		{
// 			if (low >= tab[i])
// 				low = tab[i];
// 		}
// 		++i;
// 	}
// 	return (low);
// }

// int	find_num(int tab[], int size, int num)
// {
// 	int i;

// 	i = 0;
// 	while (i < size)
// 	{
// 		if (tab[i] == num)
// 			return (i);
// 		++i;
// 	}
// 	return (-1);
// }

// 5fx

// void	replace_num(t_list *head, int move, int pos)
// {
// 	while (move--)
// 		head = head->next;
// 	*(int *)head->content = pos;
// }

// void	normalize_list(t_list *stack, int size)
// {
// 	int		i;
// 	int		n;
// 	int		tab[size];
// 	t_list	*head = stack;

// 	i = 0;
// 	while (i < size)
// 	{
// 		tab[i] = *(int *)stack->content;
// 		stack = stack->next;
// 		++i;
// 	}
// 	stack = head;

// 	n = lowest_num(tab, size);
// 	replace_num(stack, find_num(tab, size, n), 1);
// 	i = 0;
// 	while (i < size - 1)
// 	{
// 		n = next_lowest_num(tab, size, n);
// 		replace_num(stack, find_num(tab, size, n), i + 2);
// 		++i;
// 	}
// }

// int	is_sorted(t_list *stack, int size)
// {
// 	int mem;
// 	int	i;

// 	i = 0;
// 	mem = *(int *)stack->content;
// 	stack = stack->next;
// 	while (i < size - 1)
// 	{
// 		if (mem > *(int *)stack->content)
// 			return (0);
// 		mem = *(int *)stack->content;
// 		stack = stack->next;
// 		++i;
// 	}
// 	return (1);
// }

// t_list	*del_node(t_list *stack, int size)
// {
// 	int	i;
// 	t_list *tmp1;
// 	t_list *tmp2;
	
// 	i = 0;
// 	tmp1 = stack;
// 	tmp2 = stack->next;
// 	while (i < size - 1)
// 	{
// 		tmp1 = tmp1->next;
// 		++i;
// 	}
// 	tmp1->next = tmp2;
// 	free(stack);
// 	stack = tmp2;
// 	return (stack);
// }

// void	add_back(t_list **sa, t_list *sb, int size, int sb_size)
// {
// 	int		i;
// 	t_list	*tmpa;
// 	t_list	*tmpb;
	
// 	i = 0;
// 	tmpa = *sa;
// 	while (i < size - 1)
// 	{
// 		tmpa = tmpa->next;
// 		++i;
// 	}
// 	while(sb_size)
// 	{
// 		write(1, "pa\n", 3);
// 		tmpb = sb->next;
// 		sb->next = *sa;
// 		*sa = sb;
// 		sb = tmpb;
// 		--sb_size;
// 	}
// 	tmpa->next = *sa;
// }

// 5fx

// void	ra(t_list **sa)
// {
// 	write(1, "ra\n", 3);
// 	*sa = (*sa)->next;
// }

// void	pb(t_list **sa, t_list **sb, int size, int *sb_size)
// {
// 	t_list	*node;
	
// 	write(1, "pb\n", 3);
// 	node = ft_lstnew((*sa)->content);
// 	if (!*sb)
// 		*sb = node;
// 	else
// 		ft_lstadd_front(sb, node);
// 	*sa = del_node(*sa, size - *sb_size);
// 	*sb_size += 1;
// }

// void	init_var(t_list **sb, int *i, int *sb_size)
// {
// 	*sb = NULL;
// 	*i = 0;
// 	*sb_size = 0;
// }

// void	radix_sort(t_list **sa, int size)
// {
// 	int	i;
// 	int	shift;
// 	int	sb_size;
// 	t_list	*sb;

// 	shift = 0;
// 	while (!is_sorted(*sa, size))
// 	{
// 		init_var(&sb, &i, &sb_size);
// 		while (i < size)
// 		{
// 			if (((*(int *)(*sa)->content) >> shift) & 1)
// 				ra(sa);
// 			else
// 				pb(sa, &sb, size, &sb_size);
// 			++i;
// 		}
// 		add_back(sa, sb, size - sb_size, sb_size);
// 		++shift;
// 	}
// }

// char	**stack_to_list(t_list *sa)
// {
// 	char	**input;

// 	input = malloc(sizeof(char *) * 4);
// 	if (!input)
// 		error("Error: malloc failed.\n");
// 	input[0] = ft_itoa(*(int *)sa->content);
// 	input[1] = ft_itoa(*(int *)sa->next->content);
// 	input[2] = ft_itoa(*(int *)sa->next->next->content);
// 	input[3] = NULL;
// 	return (input);
// }

// 5fx

// int	sort_five(t_list **sa)
// {
// 	t_list	*sb;
// 	int		sb_size;
// 	char	**input;
// 	sb = NULL;
// 	sb_size = 0;
// 	while (*(int *)(*sa)->content != 1 && *(int *)(*sa)->content != 2)
// 		ra(sa);
// 	pb(sa, &sb, 5, &sb_size);
// 	while (*(int *)(*sa)->content != 1 && *(int *)(*sa)->content != 2)
// 		ra(sa);
// 	pb(sa, &sb, 5, &sb_size);
// 	input = stack_to_list(*sa);
// 	sort_three(input);
// 	if (*(int *)sb->content > *(int *)sb->next->content)
// 		write(1, "pa\npa\n", 6);
// 	else
// 		write(1, "sb\npa\npa\n", 9);
// 	free(sb->next->content);
// 	free(sb->next);
// 	free(sb->content);
// 	free(sb);
// 	return (0);
// }

// void	free_reel(t_list **s)
// {
// 	t_list *tmp;
	
// 	tmp = *s;
// 	*s = (*s)->next;
// 	tmp->next = NULL;
// 	while (*s)
// 	{
// 		tmp = *s;
// 		*s = (*s)->next;
// 		free(tmp->content);
// 		free(tmp);
// 	}
// }





int	main(int argc, char **argv)
{
	t_list	*sa;
	t_list	*node;
	char	**input;
	int		i;
	int		*num;
	
	sa = NULL;
	i = 0;
	if (argc < 2 || !argv[1][0])
		return (write(1, "no number.\n", 11), 0);
	if (argc > 2)
		error("Error: too much arguments.\n");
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

	while (input[i])
	{
		num = malloc(sizeof(int));
		*num = ft_atoi(input[i]);
		node = ft_lstnew(num);
		if (!sa)
			sa = node;
		else
			ft_lstadd_back(&sa, node);
		++i;
	}
	free_tab(input);
	ft_lstlast(sa)->next = sa;
	normalize_list(sa, i);
	if (i == 5)
		sort_five(&sa);
	else
		radix_sort(&sa, i);
	free_reel(&sa);
	return (0);
}
