/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: plenders <plenders@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 17:16:49 by plenders          #+#    #+#             */
/*   Updated: 2026/12/03 17:16:52 by plenders         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	ft2_lstclear(t_list **lst)
{
	t_list	*aux;
	t_list	*suivant;

	if (lst == NULL)
		return ;
	if (*lst == NULL)
		return ;
	aux = *lst;
	while (aux)
	{
		suivant = aux->next;
		if (aux == NULL)
			return ;
		free(aux->content);
		free(aux);
		aux = suivant;
	}
	*lst = NULL;
}

char	*pl_init_result(t_list **lst)
{
	char	*result;
	t_list	*aux;
	size_t	k;
	size_t	length;
	size_t	j;

	aux = *lst;
	k = 0;
	while (aux)
	{
		j = 0;
		while (((char *)aux->content)[j])
			j++;
		length = j;
		k = k + length;
		aux = aux->next;
	}
	if (k == 0)
		return (NULL);
	result = malloc(sizeof(char) * (k + 1));
	if (!result)
		return (NULL);
	return (result);
}

char	*finalize_result(t_list **lst)
{
	char	*result;
	t_list	*aux;
	size_t	length;
	size_t	k;
	size_t	i;

	aux = *lst;
	k = 0;
	result = pl_init_result(lst);
	if (result == NULL)
		return (NULL);
	while (aux)
	{
		i = 0;
		while (((char *)aux->content)[i])
			i++;
		length = i;
		i = 0;
		while (i++ < length)
			result[k + i - 1] = ((char *)aux->content)[i - 1];
		aux = aux->next;
		k = k + i - 1;
	}
	result[k] = '\0';
	return (result);
}

int	pl_loop_buf(int fd, t_list **lst, char *buf, char *residu)
{
	ssize_t	ret;

	ret = 1;
	while (ret > 0 && contains_n(buf) == 0)
	{
		if (buf[0] != '\0')
			ft_lstadd_back(lst, pl_lstnew(buf));
		ret = read(fd, buf, BUFFER_SIZE);
		if (ret == -1)
		{
			free(buf);
			ft2_lstclear(lst);
			return (-1);
		}
		buf[ret] = '\0';
	}
	if (contains_n(buf) > 0)
	{
		reste_ap_n(residu, buf);
		buf[contains_n(buf)] = '\0';
		ft_lstadd_back(lst, pl_lstnew(buf));
	}
	return (1);
}

char	*get_next_line(int fd)
{
	static char	residu[BUFFER_SIZE + 1];
	char		*buf;
	t_list		*lst;
	char		*result;
	size_t		i;

	lst = NULL;
	buf = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buf)
		return (NULL);
	buf[0] = '\0';
	buf = pl_cpy(buf, residu, BUFFER_SIZE + 1);
	i = 0;
	while (residu[i])
	{
		residu[i] = '\0';
		i++;
	}
	if (pl_loop_buf(fd, &lst, buf, residu) == -1)
		return (NULL);
	result = finalize_result(&lst);
	free(buf);
	ft2_lstclear(&lst);
	return (result);
}

//#include <fcntl.h>
//#include <stdio.h> 

/*

// Premiere version de main : to run against keyboard
int main(void)
{
	int		fd;
	char	*result;
	int 	i;

	i = 0;
	fd = 0;
	printf("fd = %d\n", fd);
	result = get_next_line(fd);
	while (result)
	{
		printf("line %d : [%s]\n", i, result);
		free(result);
		result = get_next_line(fd);
		i++;
	}
	free(result);
	close(fd);
	return (0);
}*/

/*

// Deuxieme version de main : to run against a .txt file
int	main(int argc, char **argv)
{
	int		fd;
	char	*result;
	int 	i;
	//ssize_t	ret;
	
	if (argc < 2)
		return (1);
	fd = open(argv[1], O_RDONLY);
	printf("fd = %d\n", fd);
	//printf("ret = %zd, fd = %d, buf = [%s]\n", ret, fd, buf);
	i = 0;
	result = get_next_line(fd);
	while (result)
	{
		printf("line %d : [%s]\n", i, result);
		free(result);
		result = get_next_line(fd);
		i++;
	}
	free(result);
	close(fd);
	return (0);
}*/

/*size_t	ft_strlen(char *str)
{
	size_t	i;
	
	i = 0;
	while (str[i])
		i++;
	return (i);
}*/

/*void	*ft_memset(void *s, int c, size_t n)
{
	size_t			i;
	unsigned char	*aux;

	aux = s;
	i = 0;
	while (i < n)
	{
		aux[i] = c;
		i++;
	}
	return (s);
}

void	ft_bzero(void *s, size_t n)
{
	ft_memset(s, 0, n);
	return ;
}*/

/*void reste_av_n(char **buf)
{
	size_t	i;
	
	i = 0; 
	while (i < ft_strlen(*buf) - contains_n(*buf))
	{
		(*buf)[contains_n(*buf) + i] = '\0';
		i++;
	}
}*/

/*void	pl_void(char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
	{
		str[i] = '\0';
		i++;
	}
}*/

/*void	ft_lstdelone(t_list *lst, void (*del)(void *))
{
	if (lst == NULL)
		return ;
	if (del == NULL)
		return ;
	del(lst->content);
	free(lst);
}*/

/*t_list	*ft_lstlast(t_list *lst)
{
	if (lst == NULL)
		return (NULL);
	while (lst->next != NULL)
	{
		lst = lst->next;
	}
	return (lst);
}*/

/*void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*last;

	if (*lst == NULL)
		*lst = new;
	else
	{
		last = ft_lstlast(*lst);
		last->next = new;
	}
	return ;
}*/

/*	
	ilengthresidu) > 0)
(bufcontent, buf, , reste_av_n(residu)); //
	                                     
	if (colengthntains_n(residu) > 0)
	{
		residu = reste_ap_n(residu);  // 
		return(pl_lstnew(reste_av_n(residu))); /
	if (pl_strlen(residu) == 0)  // par chance ou parce qu'on etait a la fin
	{
		ret = read(fd, buf, BUFFER_SIZE);
		if (ret = 0 || ret = -1)  
			return (NULL);
		else
			return(build_chain(buf, fd)); // 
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
	else if 
}*/
/*
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1000 get_next_line.c
xxd t1.txt  pour voir les octets l'un apres ;'autre en hexadecimal 

*/