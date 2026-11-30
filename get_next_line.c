/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenyahy <obenyahy@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 11:48:56 by obenyahy          #+#    #+#             */
/*   Updated: 2026/11/30 15:17:12 by obenyahy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>

char	*init_acc(char **left_over_p, int *acc_len, int *data_len)
{
	char *acc;

	if (*left_over_p != NULL)
	{
		*data_len = ft_strlen(*left_over_p);
		*acc_len = *data_len + 1;
		acc = *left_over_p;
		*left_over_p = NULL;
		return (acc);
	}
	*acc_len = BUFFER_SIZE + 1;
	*data_len = 0;
	acc = malloc(*acc_len * sizeof(char));
	if (acc == NULL)
		return (NULL);
	acc[0] = '\0';
	return (acc);
}

char *ft_read_loop(int fd, char *acc, int *acc_len, int *data_len)
{
	char *buffer;
	int	r;

	buffer = malloc(BUFFER_SIZE * sizeof(char));
	if (buffer == NULL)
		return (free(acc), NULL);
	r = read(fd, buffer, BUFFER_SIZE);
	while (r > 0)
	{
		if (r + *data_len + 1 > *acc_len)
		{
			acc = ft_realloc(acc, acc_len, *data_len, *data_len + r + 1);
			if (acc == NULL)
				return (free(buffer), NULL);
		}
		ft_memcpy(buffer, acc + *data_len, r);
		*data_len = *data_len + r;
		acc[*data_len] = '\0';
		if (ft_find_line(buffer, r) >= 0)
			return (free(buffer), acc);
		r = read (fd, buffer, BUFFER_SIZE);
	}
	if (r < 0)
		return (free(acc), free(buffer), NULL);
	return (free(buffer), acc);
}

char	*ft_extract_and_save(char *acc, char **left_over_p, int data_len)
{
	int	index;
	char	*line;

	index = ft_find_line(acc, data_len);
	if (index == -1)
		return (acc);
	line = malloc((index + 2) *sizeof(char));
	if (line == NULL)
		return (free(acc), NULL);
	ft_memcpy(acc, line, index + 1);
	line[index + 1] = '\0';
	if ((index + 1) < data_len)
	{
		*left_over_p = malloc((data_len - index) * sizeof(char));
		if (*left_over_p == NULL)
			return (free(acc), free(line), NULL);
		ft_memcpy(acc + index + 1, *left_over_p, data_len - index - 1);
		(*left_over_p)[data_len - index -1] = '\0';
	}
	return (free(acc), line);
}

char	*get_next_line(int fd)
{
	static char *left_over;
	char *acc;
	int	acc_len;
	int	data_len;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	acc = init_acc(&left_over, &acc_len, &data_len);
	if (acc == NULL)
		return (NULL);
	if (ft_find_line(acc, data_len) < 0)
		acc = ft_read_loop(fd, acc, &acc_len, &data_len);
	if (acc == NULL || data_len == 0)
		return (free(acc), NULL);
	return (ft_extract_and_save(acc, &left_over, data_len));
}
