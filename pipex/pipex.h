/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 15:02:26 by miflury           #+#    #+#             */
/*   Updated: 2026/03/20 12:30:36 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/wait.h>
# include "libft/libft.h"

// pipex_processes.c

void	first_process(char *filename, char **cmd, int fd[2], char **envp);
void	last_process(char *filename, char **cmd, int fd[2], char **envp);

// pipex_utils.c

void	error(char *msg);
char	*free_tab(char **tab);
int		isonly_dot_slash_space(char *argv);
int		isempty(char *arg);

#endif