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

void filter(char *res, char *target) {
	int i = 0;
	int j = 0;

	while (res[i]) {
		while (res[i + j] && target[j] && res[i + j] == target[j]) {
			++j;
		}
		if (!target[j]) {
			i += j;
			while (j--) {
				printf("*");
			}
		}
		else {
			printf("%c", res[i]);
			++i;
		}
		j = 0;
	}
}

int main(int argc, char **argv) {
	char	buff[BUFFER_SIZE];
	char	*res;
	int		i = 0;
	int		readlen;

	if (argc != 2 || !argv[1][0])
		return 1;

	res = NULL;
	while (readlen = read(0, &buff, BUFFER_SIZE)) {
		while (i < readlen) {
			res = strjoinc(res, buff[i++]);
		}
		i = 0;
	}
	filter(res, argv[1]);
	free(res);
	return 0;
}