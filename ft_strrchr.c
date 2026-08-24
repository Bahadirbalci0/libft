/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbalci <bbalci@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 11:32:44 by bbalci            #+#    #+#             */
/*   Updated: 2026/08/24 18:25:25 by bbalci           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	int	i;

	i = 0;
	while (s[i] != '\0')
		i++;
	while (c && s != &s[i])
	{
		if (s[i] == c)
			return ((char *) & s[i]);
		i--;
	}
	if ((char) c == '\0')
		return ((char *) & s[i]);
	return (NULL);
}
