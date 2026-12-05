/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: plenders <plenders@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 17:17:11 by plenders          #+#    #+#             */
/*   Updated: 2026/12/03 17:17:15 by plenders         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*pl_cpy(char *dst, char *src, size_t size)
{
	size_t	i;

	i = 0;
	while ((i < size - 1) && src[i])
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (dst);
}

int	contains_n(char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
			return (i + 1);
		i++;
	}
	return (0);
}

void	reste_ap_n(char *residu, char *buf)
{
	size_t	i;
	size_t	j;

	j = 0;
	while (buf[j])
		j++;
	i = 0;
	while (i < j - contains_n(buf))
	{
		residu[i] = buf[contains_n(buf) + i];
		i++;
	}
	residu[j - contains_n(buf)] = '\0';
	return ;
}

t_list	*pl_lstnew(char *buf)
{
	t_list	*w;
	char	*content;
	size_t	length;
	int		i;

	i = 0;
	while (buf[i])
		i++;
	length = i;
	content = malloc(sizeof(char) * (length + 1));
	if (!content)
		return (NULL);
	content = pl_cpy(content, buf, length + 1);
	w = malloc(sizeof(t_list));
	if (w == NULL)
	{
		free(content);
		return (NULL);
	}
	w->content = content;
	w->next = NULL;
	return (w);
}

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*aux;

	aux = *lst;
	if (*lst == NULL)
		*lst = new;
	else
	{
		while (aux->next != NULL)
			aux = aux->next;
		aux->next = new;
	}
	return ;
}

/* probably garbage
size_t	pl_strlen(char * str)
{
	size_t	i;
	
	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	contains_n(char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
			return (i + 1);
		i++;
	}
	return (0);
}

char *reste_av_n(static char *residu, char *buf)
{
	int	i;
	
	i = 0; 
	while (i < contains_n(residu))
	{
		buf[i] = residu[i];
		i++;
	}
	buf[i] = '\0';
	return (buf);
}

char *reste_ap_n(static char *residu, char *buf)
{
	int	i;

	i = 0;
	while (i < pl_strlen(residu) - contains_n(residu))
	{
		residu[i] = residu[contains_n(residu) + i];
		i++;
	}
	residu[pl_strlen(residu) - contains_n(residu)] = '\0';
	return (residu);
}

int	buf_init(static char *residu, char *buf, int *statut, int *fd)
{
	size_t	fd;
	size_t	l_residu;

	l_residu = pl_strlen(residu);
	if (l_residu == 0)
	{
		ret = read(*fd, buf, BUFFER_SIZE);
		add_maillon();	
	}
	while (contains_n(buf) > 0)
	{
		buf = reste_av_n(residu, buf);
		residu = reste_ap_n(residu, buf);

	}
	else if (
}*/