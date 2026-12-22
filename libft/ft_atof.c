/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atof.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:33:53 by jualissa          #+#    #+#             */
/*   Updated: 2026/12/22 13:33:53 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	is_neg(char c)
{
	if (c == '-')
		return (-1);
	else
		return (1);
}

static double	res(double res, int comma, int signe)
{
	int	powerof;

	powerof = 1;
	while (comma-- > 0)
		powerof *= 10;
	res = res / powerof;
	return (signe * res);
}

static int	count_comma(char *str)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	if (str[i] == '.')
		i++;
	while (str[i])
	{
		if (ft_isdigit(str[i]) == 1)
			count++;
		i++;
	}
	return (count);
}

double	ft_atof(char *str)
{
	double	ret;
	int		i;
	int		signe;
	int		comma;

	comma = 0;
	i = 0;
	ret = 0;
	while ((str[i] >= 9 && str[i] <= 13) || str[i] == 32)
		i++;
	signe = is_neg(str[i]);
	if (str[i] == '+' || str[i] == '-')
		i++;
	while (str[i])
	{
		if (ft_isdigit(str[i]) == 1)
			ret = ret * 10 + str[i] - '0';
		if (str[i] == '.')
			comma = count_comma(&str[i]);
		i++;
	}
	return (res(ret, comma, signe));
}
