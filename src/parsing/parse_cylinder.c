/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_cylinder.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:35:13 by jualissa          #+#    #+#             */
/*   Updated: 2026/12/22 13:35:14 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	fill_cylinder(char **w, t_cylinder *cy)
{
	if (parse_vector(w[1], -COORD_LIMIT, COORD_LIMIT, &cy->center) != 0)
		return (parse_error("cylinder invalid center"));
	if (parse_orientation(w[2], &cy->axis) != 0)
		return (parse_error("cylinder invalid axis vector"));
	if (parse_double(w[3], MIN_SIZE, COORD_LIMIT, &cy->diameter) != 0)
		return (parse_error("cylinder invalid diameter (must be > 0)"));
	if (parse_double(w[4], MIN_SIZE, COORD_LIMIT, &cy->height) != 0)
		return (parse_error("cylinder invalid height (must be > 0)"));
	if (parse_color(w[5], &cy->color) != 0)
		return (parse_error("cylinder invalid color"));
	cy->half_height = cy->height / 2.f;
	cy->radius_sq = cy->diameter * cy->diameter / 4.f;
	return (0);
}

int	parse_cylinder(char **word_split, t_scene *scene)
{
	t_cylinder	*cy;

	if (!word_split[1] || !word_split[2] || !word_split[3]
		|| !word_split[4] || !word_split[5] || word_split[6])
		return (parse_error("cylinder not correct"));
	cy = malloc(sizeof(t_cylinder));
	if (!cy)
		return (parse_error("Error malloc"));
	cy->next = NULL;
	if (fill_cylinder(word_split, cy) != 0)
	{
		free(cy);
		return (-1);
	}
	add_cylinder_back(scene, cy);
	return (0);
}
