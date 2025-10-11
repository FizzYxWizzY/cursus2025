/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 14:54:18 by miflury           #+#    #+#             */
/*   Updated: 2025/09/30 02:56:58 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*resp;
	t_list	*bloc;

	if (!f || !lst || !del)
		return (NULL);
	resp = NULL;
	while (lst)
	{
		bloc = ft_lstnew(f(lst->content));
		if (bloc == NULL)
		{
			ft_lstclear(&resp, del);
			return (NULL);
		}
		ft_lstadd_back(&resp, bloc);
		lst = lst->next;
	}
	return (resp);
}
