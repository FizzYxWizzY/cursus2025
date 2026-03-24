/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 23:01:01 by miflury           #+#    #+#             */
/*   Updated: 2026/03/24 12:51:58 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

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

void	check_cmds(char **cmd1, char **cmd2)
{
	if (cmd1 == NULL && cmd2 == NULL)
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
	// check_cmds(cmd1, cmd2);
	if (pipe(fd) == -1)
		error("Error: pipe() failed.\n");
	last_process(argv[4], cmd2, fd, envp);
	first_process(argv[1], cmd1, fd, envp);
	close(fd[0]);
	close(fd[1]);
	wait(NULL);
	wait(NULL);
	return (0);
}
