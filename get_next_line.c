/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaravan <nsaravan@student.42ip>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/24 16:48:53 by nsaravan          #+#    #+#             */
/*   Updated: 2026/05/24 18:42:32 by nsaravan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*read_file(int fd, char *bowl)
{
	char	*bucket;
	int		byte_read;

	byte_read = 1;
	bucket = malloc(BUFFER_SIZE + 1);
	if (!bucket)
		return (NULL);
	while (!has_fish(bowl) && byte_read > 0)
	{
		bowl = read_tukar(fd, bowl, bucket, &byte_read);
		if (!bowl)
			return (NULL);
	}
	free(bucket);
	return (bowl);
}

char	*read_tukar(int fd, char *bowl, char *bucket, int *byte_read)
{
	char	*temp;

	*byte_read = read(fd, bucket, BUFFER_SIZE);
	if (*byte_read == -1)
	{
		free(bucket);
		free(bowl);
		return (NULL);
	}
	bucket[*byte_read] = '\0';
	temp = bowl;
	temp = ft_strjoin(bowl, bucket);
	if (!temp)
	{
		free(bowl);
		return (NULL);
	}
	free(bowl);
	return (temp);
}

char	*extract_line(char *s)
{
	int		i;
	int		j;
	char	*line;

	if (!s || !*s)
		return (NULL);
	i = 0;
	while (s[i] && s[i] != '\n')
		i++;
	if (s[i] == '\n')
		i++;
	line = (char *)malloc(i + 1);
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = s[j];
		j++;
	}
	line[i] = '\0';
	return (line);
}

char	*save_leftovers(char *s)
{
	int		i;
	int		j;
	char	*left;

	i = 0;
	while (s[i] && s[i] != '\n')
		i++;
	if (!s[i])
	{
		free(s);
		return (NULL);
	}
	i++;
	left = malloc(ft_strlen(s + i) + 1);
	if (!left)
	{
		free(s);
		return (NULL);
	}
	j = 0;
	while (s[i])
		left[j++] = s[i++];
	left[j] = '\0';
	free(s);
	return (left);
}

char	*get_next_line(int fd)
{
	static char	*bowl;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	bowl = read_file(fd, bowl);
	if (!bowl)
		return (NULL);
	line = extract_line(bowl);
	if (!line)
	{
		free(bowl);
		bowl = NULL;
		return (NULL);
	}
	bowl = save_leftovers(bowl);
	return (line);
}
// #include <fcntl.h>
// #include <stdio.h>
// #include <stdlib.h>
// #include "get_next_line.h"
// 
// int	main(void)
// {
// 	int fd;
// 	char *line;
//
// 	fd = open("test.txt", O_RDONLY);
// 	if (fd < 0)
// 	{
// 		printf("Error opening file/n");
// 		return (1);
// 	}
// 	line = get_next_line(fd);
// 	while (line)
// 	{
// 		printf("%s", line);
// 		free (line);
// 		line = get_next_line(fd);
// 	}
//
// 	close (fd);
// 	return 0;
// } 
