/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 12:53:17 by miflury           #+#    #+#             */
/*   Updated: 2025/10/14 00:04:34 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 4
# endif

# if BUFFER_SIZE > 10000000
#  warning "BUFFER_SIZE too large. Capping to 10mb."
#  undef BUFFER_SIZE
#  define BUFFER_SIZE 10000000
# endif

typedef struct s_file
{
	int		fd;
	int		pos;
	int		read_size;
	char	buffer[BUFFER_SIZE];
}			t_file;

char		*get_next_line(int fd);
char		*ft_strjoinc(char *s, char c);
int			ft_strlens(char *s);



#endif