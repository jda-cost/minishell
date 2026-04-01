/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 03:46:43 by jda-cost          #+#    #+#             */
/*   Updated: 2025/07/02 03:46:53 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

static int	ft_count_digit(long n)
{
	int	i;

	i = 0;
	if (n == 0)
		return (1);
	if (n < 0)
		n *= (-1);
	while (n != 0)
	{
		n /= 10;
		i++;
	}
	return (i);
}

static void	ft_fill_itoa(char *itoa, long n, int len)
{
	int	start;
	int	end;

	start = 0;
	end = (len - 1);
	if (n < 0)
	{
		n *= (-1);
		itoa[0] = '-';
		start++;
	}
	while (end >= start)
	{
		itoa[end] = ((n % 10) + '0');
		n /= 10;
		end--;
	}
	itoa[len] = '\0';
}

char	*ft_itoa(int n)
{
	char	*itoa;
	long	n_long;
	int		tot_num;

	tot_num = 0;
	n_long = (long)n;
	if (n_long < 0)
		tot_num++;
	tot_num += ft_count_digit(n_long);
	itoa = malloc(sizeof(char) * (tot_num) + 1);
	if (itoa == NULL)
		return (NULL);
	ft_fill_itoa(itoa, n_long, tot_num);
	return (itoa);
}
