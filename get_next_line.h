/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaravan <nsaravan@student.42ip>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/24 17:10:22 by nsaravan          #+#    #+#             */
/*   Updated: 2026/05/24 18:40:51 by nsaravan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>
# include <stddef.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

char	*read_file(int fd, char *bowl);
char	*read_tukar(int fd, char *bowl, char *bucket, int *byte_read);
char	*extract_line(char *s);
char	*save_leftovers(char *s);
char	*get_next_line(int fd);

size_t	ft_strlen(const char *s);
int		has_fish(char *s);
char	*ft_strdup(char *src);
char	*ft_strjoin(char *s1, char const *s2);

#endif
