/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 07:18:26 by okruhlia          #+#    #+#             */
/*   Updated: 2025/11/12 01:12:21 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1000
# endif

# include <stdio.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdlib.h>

typedef struct s_list
{
	char			*string;
	size_t			str_len;
	struct s_list	*next_ptr;
}	t_list;

char	*get_next_line(int fd);
void	read_string(int fd, t_list **head, t_list **stash, size_t *str_len);
t_list	*add_next_node(char *buf, ssize_t bytes_read);
char	*copy_buf(const char *src, size_t len);
ssize_t	find_n_line(char *buf, ssize_t bytes_read);
void	free_t_list(t_list **head);
int		compile_string(char **line, t_list **head, size_t *str_len);
int		process_stash(t_list **stash, t_list **head, size_t *str_len);
void	restash(t_list **stash, t_list **head,
			size_t *str_len, ssize_t *next_n);
t_list	**attach_node(t_list **tail_ptr, char *buf,
			ssize_t len, size_t *str_len);

#endif
