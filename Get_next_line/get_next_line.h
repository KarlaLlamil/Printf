/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: karlarod <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/15 17:34:44 by karlarod          #+#    #+#             */
/*   Updated: 2025/03/20 16:41:58 by karlarod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>
# include <stdbool.h>
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 100
# endif

typedef struct s_last_call
{
	char	reserve[BUFFER_SIZE];
	bool	eof;
	bool	eol;
	int		fd;
}			t_last_call;

void	ft_strlcpy(char *dest, char *src);
char	*str_join(char *l1, char *l2);
char	*get_next_line(int fd);
#endif
