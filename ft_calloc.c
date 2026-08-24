/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbalci <bbalci@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/10 19:00:13 by bbalci            #+#    #+#             */
/*   Updated: 2026/08/23 13:18:22 by bbalci           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	size_t	count;
	void	*p;

	if (size != 0 && nmemb > (size_t) - 1 / size)
		return (NULL);
	count = nmemb * size;
	p = malloc(count);
	if (p == NULL)
		return (NULL);
	ft_memset(p, 0, count);
	return (p);
}
