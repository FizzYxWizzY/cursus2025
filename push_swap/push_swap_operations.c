/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_operations.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 18:10:46 by miflury           #+#    #+#             */
/*   Updated: 2026/04/02 19:35:14 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_list **sa)
{
	write(1, "ra\n", 3);
	*sa = (*sa)->next;
}

void	pb(t_list **sa, t_list **sb, int size, int *sb_size)
{
	t_list	*node;
	
	write(1, "pb\n", 3);
	node = ft_lstnew((*sa)->content);
	if (!*sb)
		*sb = node;
	else
		ft_lstadd_front(sb, node);
	*sa = del_node(*sa, size - *sb_size);
	*sb_size += 1;
}

void	add_back(t_list **sa, t_list *sb, int size, int sb_size)
{
	int		i;
	t_list	*tmpa;
	t_list	*tmpb;
	
	i = 0;
	tmpa = *sa;
	while (i < size - 1)
	{
		tmpa = tmpa->next;
		++i;
	}
	while(sb_size)
	{
		write(1, "pa\n", 3);
		tmpb = sb->next;
		sb->next = *sa;
		*sa = sb;
		sb = tmpb;
		--sb_size;
	}
	tmpa->next = *sa;
}

t_list	*del_node(t_list *stack, int size)
{
	int	i;
	t_list *tmp1;
	t_list *tmp2;
	
	i = 0;
	tmp1 = stack;
	tmp2 = stack->next;
	while (i < size - 1)
	{
		tmp1 = tmp1->next;
		++i;
	}
	tmp1->next = tmp2;
	free(stack);
	stack = tmp2;
	return (stack);
}
