/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbalci <bbalci@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/11 21:14:21 by bbalci            #+#    #+#             */
/*   Updated: 2026/08/19 20:46:58 by bbalci           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	s;
	size_t	f;

	if (!s1 || !set)
		return (NULL);
	s = 0;
	while (s1[s] != '\0' && ft_strchr(set, s1[s]))
	{
		s++;
	}
	f = ft_strlen(s1);
	while (f > s && ft_strchr(set, s1[f - 1]))
	{
		f--;
	}
	return (ft_substr(s1, s, f - s));
}
