/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 16:59:10 by miflury           #+#    #+#             */
/*   Updated: 2025/10/13 23:59:25 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static void	init_fd(t_file *file, int fd)
{
	if (file->fd != fd)
	{
		file->fd = fd;
		file->pos = 0;
	}
}

char	*get_next_line(int fd)
{
	static t_file	file;
	char			*line;

	line = NULL;
	init_fd(&file, fd);
	if (!file.pos)
		file.read_size = read(file.fd, file.buffer, BUFFER_SIZE);
	if (file.pos == file.read_size)
		{
			file.read_size = read(file.fd, file.buffer, BUFFER_SIZE);
			file.pos = 0;
		}
	while (file.buffer[file.pos] != '\n' && file.read_size > 0)
	{
		line = ft_strjoinc(line, file.buffer[file.pos++]);
		if (file.pos == file.read_size)
		{
			file.read_size = read(file.fd, file.buffer, BUFFER_SIZE);
			file.pos = 0;
		}
	}
	if (file.buffer[file.pos] == '\n')
			line = ft_strjoinc(line, file.buffer[file.pos++]);
	return (line);
}

// #include <stdio.h>

// int	main(int argc, char **argv)
// {
// 	char *line;
// 	if (argc != 2)
// 	{
// 		printf("Usage: ./a.out <./path_to_file>.\n");
// 		return (1);
// 	}
// 	int fd = open(argv[1], O_RDONLY);
// 	if (fd == -1) {
// 		printf("cant open the file1.\n");
// 		return 1;
// 	}
// 	printf("*---- ---- Test Starting (shouldn't be NULL)---- ----*\n");
// 	line = get_next_line(fd);
// 	while (line != NULL) {
// 		printf("Line: \"%s\"\n", line);
// 		free(line);
// 		line = get_next_line(fd);
// 	}
// 	printf("*---- ---- Testing last line (should be NULL) ---- ----*\n");
// 	printf("Line: \"%s\"\n", line);
// 	close(fd);
// 	printf("*---- ---- reached the end of file ---- ----*\n");
// 	return (0);		
// }
