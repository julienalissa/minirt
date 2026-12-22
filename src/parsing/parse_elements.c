/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_elements.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:35:16 by jualissa          #+#    #+#             */
/*   Updated: 2026/12/22 13:35:17 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	parse_ambient(char **word_split, t_scene *scene)
{
	if (scene->has_ambient)
		return (parse_error("ambient light defined twice"));
	if (!word_split[1] || !word_split[2] || word_split[3])
		return (parse_error("ambient declaration not correct"));
	if (parse_double(word_split[1], 0.0, 1.0, &scene->ambient_ratio) != 0)
		return (parse_error("ambient declaration not correct"));
	if (parse_color(word_split[2], &scene->ambient_color) != 0)
		return (parse_error("ambient declaration not correctr"));
	scene->has_ambient = 1;
	return (0);
}

int	parse_camera(char **word_split, t_scene *scene)
{
	if (scene->has_camera)
		return (parse_error("camera defined twice"));
	if (!word_split[1] || !word_split[2] || !word_split[3] || word_split[4])
		return (parse_error("camera declaration not correct"));
	if (parse_vector(word_split[1], -COORD_LIMIT, COORD_LIMIT,
			&scene->camera_pos) != 0)
		return (parse_error("camera declaration not correct"));
	if (parse_orientation(word_split[2], &scene->camera_dir) != 0)
		return (parse_error("camera declaration not correct"));
	if (parse_double(word_split[3], 0.0, 180.0, &scene->camera_fov) != 0)
		return (parse_error("camera declaration not correct"));
	scene->has_camera = 1;
	return (0);
}

int	parse_light(char **word_split, t_scene *scene)
{
	if (scene->has_light)
		return (parse_error("light defined twice"));
	if (!word_split[1] || !word_split[2] || !word_split[3] || word_split[4])
		return (parse_error("light declaration not correct"));
	if (parse_vector(word_split[1], -COORD_LIMIT, COORD_LIMIT,
			&scene->light_pos) != 0)
		return (parse_error("light declaration not correct"));
	if (parse_double(word_split[2], 0.0, 1.0, &scene->light_ratio) != 0)
		return (parse_error("light declaration not correct"));
	if (parse_color(word_split[3], &scene->light_color) != 0)
		return (parse_error("light declaration not correct"));
	scene->has_light = 1;
	return (0);
}
