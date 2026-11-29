/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ablaila <ablaila@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 16:32:13 by ablaila           #+#    #+#             */
/*   Updated: 2026/11/29 13:11:29 by ablaila          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*get_line(t_list *list)
{
	size_t	len;
	char	*line;

	len = lst_len(list);
	line = malloc(len + 1);
	if (!line)
	{
		lst_clear(&list);
		return (NULL);
	}
	line[0] = '\0';
	while (list)
	{
		ft_strlcat(line, list->content);
		list = list->next;
	}
	line[len] = '\0';
	return (line);
}

static int	check_new(char *str)
{
	while (*str)
	{
		if (*str == '\n')
			return (1);
		str++;
	}
	return (0);
}

static t_list	*stash_node(char *str)
{
	size_t	i;
	t_list	*node;

	node = malloc(sizeof(t_list));
	if (!node || !str)
		return (NULL);
	while (*str != '\n')
		str++;
	str++;
	i = 0;
	while (str[i])
		i++;
	node->content = malloc(i + 1);
	if (!node->content)
		return (NULL);
	i = 0;
	while (str[i])
	{
		node->content[i] = str[i];
		i++;
	}
	node->content[i] = '\0';
	node->next = NULL;
	return (node);
}

static int	creat_nodes(t_list **list, int fd)
{
	char	*chunk;
	long	bytes;

	while (*list == NULL || !check_new(find_last_node(*list)->content))
	{
		chunk = malloc((size_t)BUFFER_SIZE + 1);
		if (!chunk)
			return (0);
		bytes = read(fd, chunk, BUFFER_SIZE);
		if (bytes <= 0)
		{
			free(chunk);
			return (0);
		}
		chunk[bytes] = '\0';
		if (!add_node(list, chunk))
			return (0);
	}
	return (1);
}

char	*get_next_line_bonus(int fd)
{
	static t_list	*list[1024];
	t_list			*last_node;
	t_list			*node;
	char			*line;

	if (BUFFER_SIZE <= 0 || fd < 0 || fd >= 1024)
		return (NULL);
	if (!creat_nodes(&list[fd], fd))
	{
		lst_clear(&list[fd]);
		return (NULL);
	}
	line = get_line(list[fd]);
	last_node = find_last_node(list[fd]);
	node = stash_node(last_node->content);
	if (!node)
	{
		free(line);
		lst_clear(&list[fd]);
		return (NULL);
	}
	lst_clear(&list[fd]);
	list[fd] = node;
	return (line);
}
