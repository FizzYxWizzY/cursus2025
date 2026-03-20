/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 23:01:01 by miflury           #+#    #+#             */
/*   Updated: 2026/03/20 12:28:27 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

// void	error(char *msg)
// {
// 	write(2, msg, ft_strlen(msg));
// 	exit(1);
// }

// char	*free_tab(char **tab)
// {
// 	int	i;

// 	i = 0;
// 	while (tab[i])
// 		free(tab[i++]);
// 	free(tab);
// 	return (NULL);
// }

// void	first_process(char *filename, char **cmd, int fd[2], char **envp)
// {
// 	int	infile;
// 	int	pid;

// 	pid = fork();
// 	if (pid == -1)
// 		return (free_tab(cmd), error("Error: fork() failed.\n"));
// 	if (pid > 0)
// 		free_tab(cmd);
// 	if (pid == 0)
// 	{
// 		infile = open(filename, O_RDONLY);
// 		if (infile == -1)
// 			return (free_tab(cmd), close(fd[0]), close(fd[1]),
// 				error("Error: cant open() infile.\n"));
// 		if (dup2(infile, 0) == -1 || dup2(fd[1], 1) == -1)
// 			return (free_tab(cmd), close(fd[0]), close(fd[1]), close(infile),
// 				error("Error: dup2() failed.\n"));
// 		close(fd[0]);
// 		close(fd[1]);
// 		execve(cmd[0], cmd, envp);
// 		return (free_tab(cmd), close(infile),
// 			error("Error: execve() failed.\n"));
// 	}
// }

// void	last_process(char *filename, char **cmd, int fd[2], char **envp)
// {
// 	int	outfile;
// 	int	pid;

// 	pid = fork();
// 	if (pid == -1)
// 		return (free_tab(cmd), error("Error: fork() failed.\n"));
// 	if (pid > 0)
// 		free_tab(cmd);
// 	if (pid == 0)
// 	{
// 		outfile = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
// 		if (outfile == -1)
// 			return (free_tab(cmd), close(fd[0]), close(fd[1]),
// 				error("Error: cant open() outfile.\n"));
// 		if (dup2(fd[0], 0) == -1 || dup2(outfile, 1) == -1)
// 			return (free_tab(cmd), close(fd[0]), close(fd[1]), close(outfile),
// 				error("Error: dup2() failed.\n"));
// 		close(fd[0]);
// 		close(fd[1]);
// 		execve(cmd[0], cmd, envp);
// 		return (free_tab(cmd), close(outfile),
// 			error("Error: execve() failed.\n"));
// 	}
// }

char	**parse_env_path(char **envp)
{
	char	*path;
	char	**pathlist;

	while (*envp && ft_strncmp(*envp, "PATH=", 5))
		envp++;
	if (*envp == NULL)
		error("Error: no env path found.\n");
	path = ft_strtrim(*envp, "PATH=");
	if (!path)
		error("Error: ft_strtrim failed.\n");
	pathlist = ft_split(path, ':');
	free(path);
	return (pathlist);
}

// int	isempty(char *arg)
// {
// 	if (arg[0])
// 		return (0);
// 	return (1);
// }

char	**find_valid_path(char **paths, char *argv)
{
	int		i;
	char	*tmp;
	char	*line;
	char	**cmd;

	i = 0;
	if (isempty(argv))
		error("Error: empty argument(s).\n");
	cmd = ft_split(argv, ' ');
	if (!cmd)
		error("Error: ft_split failed.\n");
	while (paths[i])
	{
		tmp = ft_strjoin(paths[i++], "/");
		line = ft_strjoin(tmp, cmd[0]);
		free(tmp);
		if (access(line, F_OK | X_OK) == 0)
			return (free(cmd[0]), cmd[0] = ft_strdup(line), free(line), cmd);
		else
			free(line);
	}
	return (free_tab(cmd), NULL);
}

// int	isonly_dot_slash_space(char *argv)
// {
// 	int	i;

// 	i = 0;
// 	while (argv[i] == '.' || argv[i] == '/' || argv[i] == ' ')
// 		i++;
// 	if (argv[i])
// 		return(0);
// 	return (1);
// }

void	check_cmds(char **cmd1, char **cmd2)
{
	if (cmd1 == NULL || cmd2 == NULL)
	{
		if (cmd1)
			free_tab(cmd1);
		if (cmd2)
			free_tab(cmd2);
		error("Error: cant find a valid command(s) path(s).\n");
	}
}

void	check_args(int argc, char **argv)
{
	if (argc != 5)
		error("Usage: ./pipex <infile> <cmd1> <cmd2> <outfile>.\n");
	if (ft_strlen(argv[1]) < 1 || ft_strlen(argv[2]) < 1
		|| ft_strlen(argv[3]) < 1 || ft_strlen(argv[4]) < 1)
		error("Error: empty argument(s).\n");
	if (isonly_dot_slash_space(argv[2]) || isonly_dot_slash_space(argv[3]))
		error("Error: invalid command(s).\n");
}

int	main(int argc, char **argv, char **envp)
{
	int		fd[2];
	char	**cmd1;
	char	**cmd2;
	char	**paths;

	check_args(argc, argv);
	paths = parse_env_path(envp);
	if (!paths)
		error("Error: didnt find a path variable in env.\n");
	cmd1 = find_valid_path(paths, argv[2]);
	cmd2 = find_valid_path(paths, argv[3]);
	free_tab(paths);
	check_cmds(cmd1, cmd2);
	if (pipe(fd) == -1)
		error("Error: pipe() failed.\n");
	first_process(argv[1], cmd1, fd, envp);
	last_process(argv[4], cmd2, fd, envp);
	close(fd[0]);
	close(fd[1]);
	wait(NULL);
	wait(NULL);
	return (0);
}
