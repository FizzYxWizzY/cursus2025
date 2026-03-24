/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_processes.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 13:43:03 by miflury           #+#    #+#             */
/*   Updated: 2026/03/24 12:31:12 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	close_fds(int fd[2])
{
	close(fd[0]);
	close(fd[1]);
}

void	first_process(char *filename, char **cmd, int fd[2], char **envp)
{
	int	infile;
	int	pid;

	pid = fork();
	if (pid == -1)
		return (free_tab(cmd), error("Error: fork() failed.\n"));
	if (pid > 0)
		free_tab(cmd);
	if (pid == 0)
	{
		infile = open(filename, O_RDONLY);
		if (cmd == NULL)
		{
			return (close(fd[0]), close(fd[1]), close(infile), free_tab(cmd), sleep(2), error("Error: no valid cmd1.\n"));
		}
		if (infile == -1)
			return (free_tab(cmd), close(fd[0]), close(fd[1]),
				error("Error: cant open() infile.\n"));
		if (dup2(infile, 0) == -1 || dup2(fd[1], 1) == -1)
			return (free_tab(cmd), close(fd[0]), close(fd[1]), close(infile),
				error("Error: dup2() failed.\n"));
		close_fds(fd);
		execve(cmd[0], cmd, envp);
		return (free_tab(cmd), close(infile),
			error("Error: execve() failed.\n"));
	}
}

void	last_process(char *filename, char **cmd, int fd[2], char **envp)
{
	int	outfile;
	int	pid;

	pid = fork();
	if (pid == -1)
		return (free_tab(cmd), error("Error: fork() failed.\n"));
	if (pid > 0)
		free_tab(cmd);
	if (pid == 0)
	{
		outfile = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (cmd == NULL)
			return (close(fd[0]), close(fd[1]), close(outfile),
				error("Error: no valid cmd2.\n"));
		if (outfile == -1)
			return (free_tab(cmd), close(fd[0]), close(fd[1]),
				error("Error: cant open() outfile.\n"));
		if (dup2(fd[0], 0) == -1 || dup2(outfile, 1) == -1)
			return (free_tab(cmd), close(fd[0]), close(fd[1]), close(outfile),
				error("Error: dup2() failed.\n"));
		close_fds(fd);
		execve(cmd[0], cmd, envp);
		return (free_tab(cmd), close(outfile),
			error("Error: execve() failed.\n"));
	}
}
