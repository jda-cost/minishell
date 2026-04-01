/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 19:07:06 by jda-cost          #+#    #+#             */
/*   Updated: 2025/06/25 19:07:10 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

char	*ft_strnstr(const char *h, const char *n, size_t len)
{
	size_t	i;

	if (*n == '\0')
		return ((char *)h);
	while (*h && len > 0)
	{
		i = 0;
		while (h[i] == n[i] && len > i)
		{
			if (n[i + 1] == '\0')
				return ((char *)h);
			i++;
		}
		h++;
		len--;
	}
	return (NULL);
}
