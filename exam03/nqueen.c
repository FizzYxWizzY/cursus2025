/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nqueen.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 20:47:26 by miflury           #+#    #+#             */
/*   Updated: 2026/10/01 05:55:42 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

///  ///   UTILS   ///   ///

int has_queen(char **tab, int col) {
  int i = 0;
  while(tab[col][i] && tab[col][i] != 'x') ++i;
  
  if (tab[col][i]) return 1;
  return 0;
}

///  ///   ALGO   ///   ///

int next_pos(char **tab, int col) {
  int i = 0;
  if (!has_queen(tab, col)) {
    tab[col][0] = 'x';
    return col;
  }
	while (tab[col][i] && tab[col][i] != 'x')
    	++i;

	tab[col][i] = 'o';
    if (tab[col][i + 1]) {
    	tab[col][i + 1] = 'x';
    	return col;
    }
    else {
		// i = 0;
		// while (tab[col][i]) {
		// 	tab[col][i] = 'o';
		// 	++i;
		// }
    	return col - 1;
    }
}

///  ///   CHECKS   ///   ///

int valid_col(char **tab, int col, int lin) {
  if (col == 0) return 1;
  
  --col;
  
  while (col >= 0) {
    if (tab[col][lin] == 'x')
      return 0;
    --col;
  }
  return 1;
}

int valid_l_diag(char **tab, int col, int lin) {
  if (col == 0 || lin == 0) return 1;
  
  --col;
  --lin;
  
  while (col >= 0 && lin >= 0) {
    if (tab[col][lin] == 'x')
      return 0;
    --col;
    --lin;
  }
  
  return 1;
}

int valid_r_diag(char **tab, int col, int lin, int size) {
  if (col == 0 || lin == size - 1) return 1;
  
  --col;
  ++lin;
  
  while (col >= 0 && lin <= size - 1) {
    if (tab[col][lin] == 'x')
      return 0;
    --col;
    ++lin;
  }
  
  return 1;
}

int is_valid_line(char **tab, int col, int size) {
  int lin = 0;
  while (tab[col][lin] && tab[col][lin] != 'x')
    ++lin;
  
  if (!valid_col(tab, col, lin)
    || !valid_l_diag(tab, col, lin)
    || !valid_r_diag(tab, col, lin, size))
    return 0;
  return 1;
}

///  ///   PRINT   ///   ///

void print_pos(char **tab, int size) {
	int col = 0;
	int lin = 0;
	printf("[");
	while (col < size) {
		while (lin < size) {
			if (tab[col][lin] == 'x') {
				printf("%d", lin);
			}
			++lin;
		}
		if (col < size - 1)
			printf(", ");
		++col;
		lin = 0;
	}
	printf("]\n");
}

int main() {
  int size = 10;
  char **tab;
  tab = malloc(sizeof(char *) * (size + 1));
  tab[size] = NULL;
  int i = 0;
  int j = 0;
  while (i < size) {
    tab[i] = malloc(sizeof(char) * (size + 1));
    while (j < size) {
      tab[i][j] = 'o';
      ++j;
    }
    j = 0;
    tab[i][size] = '\0';
    ++i;
  }
  i = 0;
  j = 0;
  
  while (i >= 0) {
    int prev_i = i;
    i = next_pos(tab, i);

    // On ne valide et n'avance que si on a placé une reine sur la ligne courante
	if (prev_i == i && is_valid_line(tab, i, size)) {
      ++i;
    }

    if (i == size) {
		print_pos(tab, size);
    	--i;
    }
  }
  
  i = 0;
  while (tab[i]) {
    free(tab[i]);
    ++i;
  }
  free(tab);
  
  return 0;
}