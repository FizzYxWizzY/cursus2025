/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 14:55:22 by miflury           #+#    #+#             */
/*   Updated: 2025/09/30 02:57:03 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstnew(void *content)
{
	t_list	*bloc;

	bloc = (t_list *)ft_calloc(sizeof(t_list), 1);
	if (!bloc)
		return (NULL);
	bloc->content = content;
	bloc->next = NULL;
	return (bloc);
}
