/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line_bonus.c                              :+:    :+:            */
/*                                                     +:+                    */
/*   By: oznachki <oznachki@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/01/03 14:21:48 by oznachki      #+#    #+#                 */
/*   Updated: 2026/01/03 16:32:50 by oznachki      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h> //open
#include "get_next_line_bonus.h"

char	*read_from_file(int fd, char **stash)
{
	char	*temp_buff;
	ssize_t	bytes_read;

	temp_buff = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!temp_buff)
		return (free(*stash), NULL);
	bytes_read = 1;
	while (ft_strchr(*stash, '\n') == NULL && bytes_read > 0)
	{
		bytes_read = read(fd, temp_buff, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free(temp_buff);
			free(*stash);
			return (NULL);
		}
		temp_buff[bytes_read] = '\0';
		if (bytes_read == 0)
			break ;
		*stash = ft_strjoin(*stash, temp_buff);
		if (!(*stash))
			return (free(temp_buff), NULL);
	}
	free(temp_buff);
	return (*stash);
}

char	*extract_line(char *stash)
{
	size_t	i;
	size_t	line_len;
	char	*line;

	if (!stash || stash[0] == '\0')
		return (NULL);
	line_len = 0;
	while (stash[line_len] && stash[line_len] != '\n')
		line_len++;
	if (stash[line_len] == '\n')
		line_len++;
	line = malloc(line_len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < line_len)
	{
		line[i] = stash[i];
		i++;
	}
	line[line_len] = '\0';
	return (line);
}

char	*trim_line(char **stash)
{
	size_t	i;
	size_t	j;
	char	*new_line;

	i = 0;
	while ((*stash)[i] && (*stash)[i] != '\n')
		i++;
	if (!(*stash)[i])
	{
		free(*stash);
		return (NULL);
	}
	new_line = malloc(sizeof(char) * (ft_strlen(*stash) - i + 1));
	if (!new_line)
	{
		free(*stash);
		return (NULL);
	}
	i++;
	j = 0;
	while ((*stash)[i])
		new_line[j++] = (*stash)[i++];
	new_line[j] = '\0';
	free(*stash);
	return (new_line);
}

char	*get_next_line(int fd)
{
	static char	*stash[OPEN_MAX];
	char		*line;

	if (fd < 0 || fd >= OPEN_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	stash[fd] = read_from_file(fd, &stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = extract_line(stash[fd]);
	if (line == NULL)
	{
		if (stash[fd] != NULL)
		{
			free(stash[fd]);
			stash[fd] = NULL;
		}
		return (0);
	}
	stash[fd] = trim_line(&stash[fd]);
	return (line);
}

// #include <stdio.h>
// int	main(void)
// {
// 	int fd1, fd2, fd3;
//     char *line;
//     fd1 = open("file1.txt", O_RDONLY);
//     fd2 = open("file2.txt", O_RDONLY);
//     fd3 = 42;
//     line = get_next_line(fd1);
//     printf("FD1: %s", line);
//     free(line);
//     line = get_next_line(fd2);
//     printf("FD2: %s", line);
//     free(line);
//     line = get_next_line(fd1);
//     printf("FD1: %s", line);
//     free(line);
// 	line = get_next_line(fd2);
//     printf("FD2: %s", line);
//     free(line);  
//     line = get_next_line(fd3);
//     if (line == NULL)
//         printf("FD3: NULL\n");
//     close(fd1);
//     close(fd2);
//     return (0);
// }