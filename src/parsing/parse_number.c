/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_number.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:35:22 by jualissa          #+#    #+#             */
/*   Updated: 2026/12/22 13:35:23 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	check_error_nb(char *str)
{
	int	i;
	int	nb_dot;
	int	nb_digits;

	i = 0;
	nb_dot = 0;
	nb_digits = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (!ft_isdigit(str[i]))
		return (0);
	while (str[i])
	{
		if (str[i] == '.' && !nb_dot)
			nb_dot = 1;
		else if (ft_isdigit(str[i]))
			nb_digits++;
		else
			return (0);
		i++;
	}
	if (nb_digits == 0 || !ft_isdigit(str[i - 1]))
		return (0);
	return (1);
}

int	parse_double(char *str, double min, double max, double *res)
{
	double	value;

	if (!check_error_nb(str))
		return (-1);
	value = ft_atof(str);
	if (value < min || value > max)
		return (-1);
	*res = value;
	return (0);
}
