/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbalci <bbalci@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/06 15:42:26 by bbalci            #+#    #+#             */
/*   Updated: 2026/08/23 13:20:37 by bbalci           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	unsigned char	*str;
	size_t			i;

	i = 0;
	if (s == NULL)
	{
		return (NULL);
	}
	str = (unsigned char *) s;
	while (i < n)
	{
		if (str[i] == (unsigned char) c)
		{
			return ((void *) & str[i]);
		}
		i++;
	}
	return (NULL);
}
