/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenyahy <obenyahy@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 12:06:04 by obenyahy          #+#    #+#             */
/*   Updated: 2026/11/30 15:00:49 by obenyahy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_strlen(char *s)
{
	int	len;

	len = 0;
	while (s[len])
		len++;
	return (len);
}

int	ft_find_line(char *s, int len)
{
	int	i;

	i = 0;
	while (i < len)
	{
		if (s[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

void	ft_memcpy(char *src, char *dest, int len)
{
	int	i;
	
	i = 0;
	while (i < len)
	{
		dest[i] = src[i];
		i++;
	}
}

char *ft_realloc(char *acc, int *acc_len, int data_len, int need)
{
	char *new_acc;

	while (*acc_len < need)
		*acc_len = *acc_len * 2;
	new_acc = malloc(*acc_len * sizeof(char));
	if (new_acc == NULL)
		return (free(acc), NULL);
	ft_memcpy(acc, new_acc, data_len);
	return (free(acc), new_acc);
}
