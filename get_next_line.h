/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenyahy <obenyahy@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 18:02:01 by obenyahy          #+#    #+#             */
/*   Updated: 2026/11/29 18:29:27 by obenyahy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

#include <unistd.h>
#include <stdlib.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 64
#endif

char *get_next_line(int fd);
int	ft_strlen(char *s);
void	ft_memcpy(char *src, char *dest, int len);
char *ft_realloc(char *acc, int *acc_len, int data_len, int need);

#endif
