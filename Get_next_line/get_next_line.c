/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: karlarod <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/15 16:22:05 by karlarod          #+#    #+#             */
/*   Updated: 2025/03/24 20:05:49 by karlarod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*find_eol(char *line, t_last_call *remainder)
{
	char		*pst;
	size_t		i;

	i = 0;
	pst = line;
	if (line == NULL)
		return (NULL);
	while (line[i] != '\0')
	{
		if (*pst != '\n')
			++pst;
		++i;
	}
	if (*pst == '\n' && *(pst + 1) != '\0')
	{
		++pst;
		ft_strlcpy(remainder->reserve, pst);
		*pst = '\0';
		remainder->eol = true;
	}
	else if (*pst == '\n' && *(pst + 1) == '\0')
		remainder->eol = true;
	else
		remainder->eol = false;
	return (line);
}

static char	*tail_line(char	*line_1, ssize_t nbytes, t_last_call *remainder)
{
	char	*line_2;

	line_2 = malloc(BUFFER_SIZE + 1);
	if (line_2 == NULL)
		return (free(line_1), NULL);
	while (remainder->eol == false && nbytes > 0)
	{
		nbytes = read(remainder->fd, line_2, BUFFER_SIZE);
		if (nbytes < 0)
			return (free(line_1), free(line_2), NULL);
		line_2[nbytes] = '\0';
		if (nbytes > 0)
		{
			line_2 = find_eol(line_2, remainder);
			line_1 = str_join(line_1, line_2);
			if (line_1 == NULL)
				return (NULL);
		}
		if (nbytes < BUFFER_SIZE)
			remainder->eof = true;
	}
	return (free(line_2), line_1);
}

static char	*head_line(char	*line_1, t_last_call *remainder)
{
	ssize_t		nbytes;

	nbytes = read(remainder->fd, line_1, BUFFER_SIZE);
	if (nbytes <= 0)
	{
		remainder->eof = false;
		return (free(line_1), NULL);
	}
	line_1[nbytes] = '\0';
	if (nbytes > 0 && remainder->eof == true)
		return (line_1);
	else if (nbytes < BUFFER_SIZE && remainder->eof == false)
		remainder->eof = true;
	return (line_1);
}

static bool	validate_parameters(int fd, t_last_call *remainder)
{
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (false);
	if (remainder->fd != fd)
	{
		remainder->fd = fd;
		remainder->reserve[0] = '\0';
		remainder->eof = false;
	}
	return (true);
}

char	*get_next_line(int fd)
{
	char				*line_1;
	static t_last_call	remainder;

	if (!(validate_parameters(fd, &remainder)))
		return (NULL);
	line_1 = malloc(BUFFER_SIZE + 1);
	if (line_1 == NULL)
		return (NULL);
	if (remainder.reserve[0] != '\0')
	{
		ft_strlcpy(line_1, remainder.reserve);
		remainder.reserve[0] = '\0';
	}
	else
	{
		line_1 = head_line(line_1, &remainder);
		if (line_1 == NULL)
			return (NULL);
	}
	line_1 = find_eol(line_1, &remainder);
	if (remainder.eol == true || remainder.eof == true)
		return (line_1);
	line_1 = tail_line(line_1, 1, &remainder);
	return (line_1);
}
