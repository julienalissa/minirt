/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 13:42:11 by jualissa          #+#    #+#             */
/*   Updated: 2025/10/02 23:32:30 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_len_nu(long nb, int flag)
{
	int	len;

	len = flag;
	if (nb == 0)
		return (1);
	while (nb > 0)
	{
		nb = nb / 10;
		len++;
	}
	return (len);
}

static void	ft_smaller_than_zero(long *nb, int *flag)
{
	if (*nb < 0)
	{
		*flag = 1;
		*nb = *nb * -1;
	}
}

char	*ft_itoa(int nbr)
{
	long	nb;
	int		len;
	int		flag;
	char	*res;

	flag = 0;
	len = 0;
	nb = nbr;
	ft_smaller_than_zero(&nb, &flag);
	len = ft_len_nu(nb, flag);
	res = malloc(sizeof(char) * (len + 1));
	if (!res)
		return (NULL);
	res[len] = '\0';
	while (len-- > 0)
	{
		res[len] = (nb % 10) + '0';
		nb = nb / 10;
	}
	if (flag == 1)
		res[0] = '-';
	return (res);
}
