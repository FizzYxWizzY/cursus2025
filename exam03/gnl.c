/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gnl.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 00:00:00 by miflury           #+#    #+#             */
/*   Updated: 2026/10/01 01:34:48 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <fcntl.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 4
#endif

int slen(char *s) {
	int i = 0;
	while (s[i])
		++i;
	return i;
}

char *strjoinc(char *line, char c) {
	char *tmp;
	int i = 0;
	
	if (!line) {
		tmp = malloc(sizeof(char) * 2);
	}
	else {
		tmp = malloc(sizeof(char) * (slen(line) + 2));
	}
	if (!tmp) {
		if (line) free(line);
		return NULL;
	
	}

	while (line && line[i]) {
		tmp[i] = line[i];
		++i;
	}
	tmp[i++] = c;
	tmp[i] = '\0';
	
	if (line) free(line);
	return tmp;
}

char *get_next_line(int fd) {
	static int	pos = 0;
	static int	readlen = 0;
	static char	buff[BUFFER_SIZE];
	char		*line = NULL;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);

	while (1) {
		if (pos >= readlen) {
			pos = 0;
			readlen = read(fd, &buff, BUFFER_SIZE);
			if (readlen == -1) {
				if (line) free(line);
				return NULL;
			}
			if (readlen == 0) return line;
		}
		if (buff[pos] == '\n') {
			line = strjoinc(line, buff[pos++]);
			return line;
		}
		line = strjoinc(line, buff[pos++]);
	}
}

int main(int argc, char **argv) {
	int fd = open("txt/test.txt", O_RDONLY);
	char *line;
	line = get_next_line(fd);
	while (line) {
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	return 0;
}