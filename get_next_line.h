/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: plenders <plenders@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 17:17:32 by plenders          #+#    #+#             */
/*   Updated: 2026/12/03 17:17:36 by plenders         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}	t_list;

char	*pl_cpy(char *dst, char *src, size_t size);
int		contains_n(char *str);
void	reste_ap_n(char *residu, char *buf);
t_list	*pl_lstnew(char *buf);
void	ft_lstadd_back(t_list **lst, t_list *new);
void	ft2_lstclear(t_list **lst);
char	*pl_init_result(t_list **lst);
char	*finalize_result(t_list **lst);
int		pl_loop_buf(int fd, t_list **lst, char *buf, char *residu);
char	*get_next_line(int fd);

#endif
