/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 14:52:14 by miflury           #+#    #+#             */
/*   Updated: 2025/09/30 02:56:42 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*bloc;

	while (*lst)
	{
		bloc = (*lst)->next;
		ft_lstdelone(*lst, del);
		*lst = bloc;
	}
	free(*lst);
	*lst = NULL;
}
