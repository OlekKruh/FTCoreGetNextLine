/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 07:18:26 by okruhlia          #+#    #+#             */
/*   Updated: 2025/11/12 01:11:28 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static t_list	*stash = NULL;
	t_list			*head;
	char			*line;
	size_t			str_len;

	head = NULL;
	line = NULL;
	str_len = 0;
	if (fd < 0 != 0 || (read(fd, 0, 0) < 0))
		return (NULL);
	if (!process_stash(&stash, &head, &str_len))
		read_string(fd, &head, &stash, &str_len);
	if (!head)
		return (NULL);
	compile_string(&line, &head, &str_len);
	return (line);
}

void	read_string(int fd, t_list **head, t_list **stash, size_t *str_len)
{
	t_list	**tail_ptr;
	ssize_t	bytes_read;
	ssize_t	nl_pos;
	char	buf[BUFFER_SIZE];

	if (*head)
		tail_ptr = &((*head)->next_ptr);
	else
		tail_ptr = head;
	bytes_read = read(fd, buf, BUFFER_SIZE);
	while (bytes_read > 0)
	{
		nl_pos = find_n_line(buf, bytes_read);
		if (nl_pos == -1)
			tail_ptr = attach_node(tail_ptr, buf, bytes_read, str_len);
		else
		{
			tail_ptr = attach_node(tail_ptr, buf, nl_pos + 1, str_len);
			if (bytes_read - (nl_pos + 1) > 0)
				*stash = add_next_node(buf + nl_pos + 1,
						bytes_read - (nl_pos + 1));
			break ;
		}
		bytes_read = read(fd, buf, BUFFER_SIZE);
	}
}

t_list	**attach_node(t_list **tail_ptr, char *buf,
						ssize_t len, size_t *str_len)
{
	t_list	*new_node;

	*str_len += len;
	new_node = add_next_node(buf, len);
	*tail_ptr = new_node;
	return (&new_node->next_ptr);
}

int	process_stash(t_list **stash, t_list **head, size_t *str_len)
{
	ssize_t	next_n;

	if (*stash == NULL)
		return (0);
	next_n = find_n_line((*stash)->string, (*stash)->str_len);
	if (next_n >= 0)
	{
		restash(&*stash, &*head, str_len, &next_n);
		return (1);
	}
	*head = *stash;
	*str_len += (*stash)->str_len;
	*stash = NULL;
	return (0);
}

void	restash(t_list **stash, t_list **head, size_t *str_len, ssize_t *next_n)
{
	t_list	*new_node;
	t_list	*new_stash;

	new_node = add_next_node((*stash)->string, (*next_n) + 1);
	*head = new_node;
	*str_len += *next_n + 1;
	if ((*stash)->str_len - (*next_n + 1) > 0)
	{
		new_stash = add_next_node((*stash)->string + *next_n + 1,
				(*stash)->str_len - (*next_n + 1));
	}
	else
		new_stash = NULL;
	free_t_list(stash);
	*stash = new_stash;
}

//void	read_string(int fd, t_list **head, t_list **stash, size_t *str_len)
//{
//	t_list	**tail_ptr;
//	t_list	*new_node;
//	ssize_t	bytes_read;
//	ssize_t	n_signed;
//	char	buf[BUFFER_SIZE];
//
//	n_signed = 0;
//	new_node = NULL;
//	if (*head)
//		tail_ptr = &((*head)->next_ptr);
//	else
//		tail_ptr = head;
//	bytes_read = read(fd, buf, BUFFER_SIZE);
//	while (bytes_read > 0)
//	{
//		n_signed = find_n_line(buf, bytes_read);
//		if (n_signed == -1)
//		{
//			*str_len += bytes_read;
//			new_node = add_next_node(buf, bytes_read);
//			*tail_ptr = new_node;
//			tail_ptr = &new_node->next_ptr;
//		}
//		else
//		{
//			*str_len += n_signed + 1;
//			new_node = add_next_node(buf, n_signed + 1);
//			*tail_ptr = new_node;
//			ssize_t tail_len = bytes_read - (n_signed + 1);
//			if (tail_len > 0)
//				*stash = add_next_node(buf + n_signed + 1, tail_len);
//			else
//				*stash = NULL;
//			break ;
//		}
//		bytes_read = read(fd, buf, BUFFER_SIZE);
//	}
//}