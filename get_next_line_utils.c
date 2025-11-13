/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 07:27:57 by okruhlia          #+#    #+#             */
/*   Updated: 2025/11/12 01:12:07 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

t_list	*add_next_node(char *buf, ssize_t bytes_read)
{
	t_list	*new_node;
	char	*str_in_node;

	if (bytes_read <= 0)
		return (NULL);
	new_node = malloc(sizeof(t_list));
	if (!new_node)
		return (NULL);
	str_in_node = copy_buf(buf, (size_t)bytes_read);
	if (!str_in_node)
	{
		free(new_node);
		return (NULL);
	}
	new_node->string = str_in_node;
	new_node->str_len = bytes_read;
	new_node->next_ptr = NULL;
	return (new_node);
}

char	*copy_buf(const char *src, size_t len)
{
	char	*dest;
	size_t	id;

	if (src == NULL || len == 0)
		return (NULL);
	dest = malloc(len + 1);
	if (!dest)
		return (NULL);
	id = 0;
	while (id < len)
	{
		dest[id] = src[id];
		id++;
	}
	dest[id] = '\0';
	return (dest);
}

ssize_t	find_n_line(char *buf, ssize_t bytes_read)
{
	ssize_t	id;

	id = 0;
	while (id < bytes_read)
	{
		if (buf[id] == '\n')
			return (id);
		id++;
	}
	return (-1);
}

int	compile_string(char **line, t_list **head, size_t *line_len)
{
	t_list	*current;
	size_t	line_id;
	size_t	node_id;

	line_id = 0;
	current = NULL;
	*line = malloc((*line_len) + 1);
	if (!(*line))
		return (0);
	current = *head;
	while (current)
	{
		node_id = 0;
		while (node_id < current->str_len)
		{
			(*line)[line_id++] = current->string[node_id++];
		}
		current = current->next_ptr;
	}
	(*line)[line_id] = '\0';
	free_t_list(&(*head));
	return (1);
}

void	free_t_list(t_list **head)
{
	t_list	*current;
	t_list	*next_node;

	current = *head;
	while (current)
	{
		next_node = current->next_ptr;
		if (current->string)
		{
			free(current->string);
			current->str_len = 0;
		}
		free(current);
		current = next_node;
	}
	*head = NULL;
}
