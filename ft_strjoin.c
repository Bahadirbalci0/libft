/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbalci <bbalci@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/11 15:27:55 by bbalci            #+#    #+#             */
/*   Updated: 2026/08/19 11:42:50 by bbalci           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	len_1;
	size_t	len_2;
	char	*result;

	if (!s1 || !s2)
		return (NULL);
	len_1 = ft_strlen(s1);
	len_2 = ft_strlen(s2);
	result = (char *) malloc(sizeof(char) * (len_1 + len_2 + 1));
	if (!result)
		return (NULL);
	ft_strlcpy(result, s1, len_1 + 1);
	ft_strlcat(result, s2, len_1 + len_2 + 1);
	return (result);
}
