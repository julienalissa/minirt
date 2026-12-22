/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_vector.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:35:34 by jualissa          #+#    #+#             */
/*   Updated: 2026/12/22 13:35:35 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	valid_vector_format(char *str)
{
	int	index;
	int	nb_commas;

	index = 0;
	nb_commas = 0;
	while (str[index])
	{
		if (str[index] == ',')
		{
			if (index == 0 || !str[index + 1] || str[index + 1] == ',')
				return (0);
			nb_commas++;
		}
		index++;
	}
	if (nb_commas == 2)
		return (1);
	return (0);
}

int	parse_vector(char *str, double min, double max, t_vec *vec)
{
	char	**parts;
	int		error_code;

	if (!valid_vector_format(str))
		return (-1);
	parts = ft_split(str, ',');
	if (!parts)
		return (parse_error("Error malloc"));
	if (!parts[0] || !parts[1] || !parts[2] || parts[3])
	{
		free_split(parts);
		return (-1);
	}
	error_code = parse_double(parts[0], min, max, &vec->x);
	if (error_code == 0)
		error_code = parse_double(parts[1], min, max, &vec->y);
	if (error_code == 0)
		error_code = parse_double(parts[2], min, max, &vec->z);
	free_split(parts);
	return (error_code);
}

int	parse_color(char *str, t_color *color)
{
	int		error_code;
	t_vec	rgb;

	error_code = parse_vector(str, 0.0, 255.0, &rgb);
	if (error_code != 0)
		return (error_code);
	color->r = rgb.x / 255.0f;
	color->g = rgb.y / 255.0f;
	color->b = rgb.z / 255.0f;
	return (0);
}

int	parse_orientation(char *str, t_vec *vec)
{
	int	error_code;

	error_code = parse_vector(str, -1.0, 1.0, vec);
	if (error_code != 0)
		return (error_code);
	if (vec_length(*vec) < 0.000001)
		return (-1);
	*vec = vec_normalize(*vec);
	return (0);
}
