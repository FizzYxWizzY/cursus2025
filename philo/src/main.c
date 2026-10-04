/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/03 20:51:26 by miflury           #+#    #+#             */
/*   Updated: 2026/10/03 20:51:30 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	main(int argc, char **argv)
{
	t_rules	rules;

	if (argc < 5 || argc > 6)
	{
		printf("Bad Arguments.\n");
		return (1);
	}
	if (make_rules(&rules, argv, argc))
		return (1);
	if (make_philo_thread(&rules))
	{
		printf("Thread error.\n");
		return (1);
	}
	return (0);
}
