/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: karlarod <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 14:53:44 by karlarod          #+#    #+#             */
/*   Updated: 2025/03/18 19:48:06 by karlarod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	ft_strlcpy(char *dest, char *src)
{
	size_t	i;

	i = 0;
	while (src[i] != '\0')
	{
		dest[i] = src[i];
		++i;
	}
	dest[i] = '\0';
}

static int	str_len(char *l1, char *l2)
{
	size_t	len_l1;
	size_t	len_l2;

	len_l1 = 0;
	len_l2 = 0;
	while (l1[len_l1] != '\0')
		++len_l1;
	while (l2 [len_l2] != '\0')
		++len_l2;
	return (len_l1 + len_l2 + 1);
}

char	*str_join(char	*l1, char *l2)
{
	size_t	i;
	char	*line;

	i = 0;
	line = (char *)malloc(str_len(l1, l2));
	if (line != NULL)
	{
		while (l1[i] != '\0')
		{
			line[i] = l1[i];
			++i;
		}
		ft_strlcpy((line + i), l2);
	}
	else
		free(l2);
	free(l1);
	return (line);
}
