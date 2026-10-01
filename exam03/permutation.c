/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   permutation.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 22:11:07 by miflury           #+#    #+#             */
/*   Updated: 2026/09/30 22:20:15 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void sort_string(char *string, int len) {
  int i = 0;
  int j = 1;
  char tmp;
  while (i < len - 1) {
    j = i + 1;
    while (j < len) {
      if (string[i] > string[j]) {
        tmp = string[i];
        string[i] = string[j];
        string[j] = tmp;
      }
      ++j;
    }
    ++i;
  }
}

void reverse(char *str, int start, int end)
{
    while (start < end)
    {
        swap(str, start, end);
        start++;
        end--;
    }
}

void swap(char *string, int i, int j)
{
  char tmp = string[i];
  string[i] = string[j];
  string[j] = tmp;
}

int next_permutation(char *string,int len) {
  int i = len - 2;
  while (i >= 0 && string[i] > string[i + 1])
    i--;
  if (i < 0)
    return 0;
  
  int j = len - 1;
  while (string[j] < string[i])
    j--;  
  
  swap(string, i, j);
  reverse(string, i + 1, len - 1);
  return 1; 
}

int main() {
  char *string = malloc(sizeof(char) * 5);
  string[0] = 'd';
  string[1] = 'c';
  string[2] = 'b';
  string[3] = 'a';
  string[4] = '\0';
  
  
  int len = 4;
  
  // printf("%s\n", string);
  
  sort_string(string, len);
  
  printf("first: %s\n", string);
  
  while (next_permutation(string, len)) {
    printf("next: %s\n", string);
  }
  
  
  return 0;
}