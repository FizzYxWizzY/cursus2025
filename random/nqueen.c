/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nqueen.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 12:58:55 by miflury           #+#    #+#             */
/*   Updated: 2026/04/04 13:23:28 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

int check_col(int size, int tab[size][size], int lin, int col) {
  int i = 0;
  while (i < size) {
    if (tab[i][col] == 1 && i != lin)
      return 1;
    ++i;
  }
  return 0;
}

int check_line(int size, int tab[size][size], int lin, int col) {
  int j = 0;
  while (j < size) {
    if (tab[lin][j] == 1 && j != col)
      return 1;
    ++j;
  }
  return 0;
}

int check_diag_left(int size, int tab[size][size], int lin, int col) {
	(void)size;
  int i = lin - 1;
  int j = col - 1;
  while (i >= 0 && j >= 0) {
    if (tab[i][j] == 1)
      return 1;
  --i;
  --j;
  }
  return 0;
}

int check_diag_right(int size, int tab[size][size], int lin, int col) {
  int i = lin - 1;
  int j = col + 1;
  while (i >= 0 && j < size) {
    if (tab[i][j] == 1)
      return 1;
  --i;
  ++j;
  }
  return 0;
}

// check si safe place
int is_safe(int size, int tab[size][size], int lin, int col) {
  if (check_line(size, tab, lin, col)
    || check_col(size, tab, lin, col)
    || check_diag_left(size, tab, lin, col)
    || check_diag_right(size, tab, lin, col))
    return 0;
  return (1);
}

// print valid result
void print_valid(int size, int tab[size][size]) {
  int i = 0;
  while (i < size) {
    int j = 0;
    while (j < size) {
      printf("%d", tab[i][j]);
      ++j;
    }
    printf("\n");
    ++i;
  }
  printf("\n");
}

void erase_tab(int size, int tab[size][size])
{
  int i = 0;
  
  while (i < size) {
    int j = 0;
    while (j < size) {
      tab[i][j] = 0;
      ++j;
    }
    ++i;
  }
}

void  nqueen(int size, int tab[size][size], int count) {
  if (count == size)
  {
    print_valid(size, tab);
    return;
  }
  
  int j = 0;
  while (j < size) {
    if (is_safe(size, tab, count, j))
    {
      tab[count][j] = 1;
      nqueen(size, tab, count + 1);
      tab[count][j] = 0;
    }
    ++j;
  }
}



int main(int argc, char **argv) {
	if (argc != 2)
    return (1);
	int size = atoi(argv[1]);
  if (size <= 0)
    return (1);

  int tab[size][size]; // on fait le board vide
  int i = 0;
  while (i < size)
  {
    int j = 0;
    while (j < size)
    {
      tab[i][j] = 0;
      ++j;
    }
    ++i;  
  }
  nqueen(size, tab, 0);
  return 0;
}