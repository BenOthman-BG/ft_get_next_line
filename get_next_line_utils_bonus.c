/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenyahy <obenyahy@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 09:46:48 by obenyahy          #+#    #+#             */
/*   Updated: 2026/12/02 09:49:48 by obenyahy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(char *s)
{
	size_t	len;

	len = 0;
	while (s[len])
		len++;
	return (len);
}

ssize_t	ft_find_line(char *s, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		if (s[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

void	ft_memcpy(char *src, char *dest, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		dest[i] = src[i];
		i++;
	}
}

char	*ft_realloc(char *acc, size_t *acc_len, size_t data_len, size_t need)
{
	char	*new_acc;

	while (*acc_len < need)
		*acc_len = *acc_len * 2;
	new_acc = malloc(*acc_len * sizeof(char));
	if (new_acc == NULL)
		return (free(acc), NULL);
	if (data_len > 0)
		ft_memcpy(acc, new_acc, data_len);
	return (free(acc), new_acc);
}
