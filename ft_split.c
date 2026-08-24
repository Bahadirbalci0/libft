/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbalci <bbalci@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 12:53:26 by bbalci            #+#    #+#             */
/*   Updated: 2026/08/21 19:23:47 by bbalci           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	word_nb(char const *s, char c)
{
	int	counter;
	int	i;

	i = 0;
	counter = 0;
	if (!s)
		return (0);
	while (s[i] == c && s[i])
		i++;
	if (s[i])
	{
		counter++;
		i++;
	}
	while (s[i])
	{
		if (s[i] != c && i != 0 && (s[i - 1] == c))
			counter++;
		i++;
	}
	return (counter);
}

static void	freeptr(char **ptr, int a)
{
	while (a >= 0)
	{
		free(ptr[a]);
		a--;
	}
	free(ptr);
}

static char	**filling(char const *str, char c, char **new)
{
	int	i;
	int	a;
	int	start;

	i = 0;
	a = 0;
	while (str[i])
	{
		while (str[i] == c)
			i++;
		if (!str[i])
			break ;
		start = i;
		while (str[i] && str[i] != c)
			i++;
		new[a] = ft_substr(str, start, i - start);
		if (!new[a])
		{
			freeptr(new, a - 1);
			return (NULL);
		}
		a++;
	}
	new[a] = NULL;
	return (new);
}

char	**ft_split(char const *str, char c)
{
	int		word_c;
	char	**new;

	if (!str)
		return (NULL);
	word_c = word_nb(str, c);
	new = malloc(sizeof(char *) * (word_c + 1));
	if (!new)
		return (NULL);
	new = filling(str, c, new);
	if (!new)
		return (NULL);
	return (new);
}
