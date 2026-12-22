/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_scene_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:35:26 by jualissa          #+#    #+#             */
/*   Updated: 2026/12/22 13:35:26 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	check_rt_file(char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len <= 3)
		return (parse_error("file must have .rt extension"));
	if (ft_strcmp(filename + len - 3, ".rt") != 0)
		return (parse_error("file must have .rt extension"));
	return (0);
}

int	check_mandatory_elements(t_scene *scene)
{
	if (!scene->has_camera)
		return (parse_error("missing camera"));
	if (!scene->has_ambient)
		return (parse_error("missing ambient light"));
	return (0);
}

static int	put_element(char **word_split, t_scene *scene)
{
	if (ft_strcmp(word_split[0], "A") == 0)
		return (parse_ambient(word_split, scene));
	if (ft_strcmp(word_split[0], "C") == 0)
		return (parse_camera(word_split, scene));
	if (ft_strcmp(word_split[0], "L") == 0)
		return (parse_light(word_split, scene));
	if (ft_strcmp(word_split[0], "sp") == 0)
		return (parse_sphere(word_split, scene));
	if (ft_strcmp(word_split[0], "pl") == 0)
		return (parse_plane(word_split, scene));
	if (ft_strcmp(word_split[0], "cy") == 0)
		return (parse_cylinder(word_split, scene));
	return (parse_error("problem name element"));
}

int	split_line_and_put_element(char *line, t_scene *scene)
{
	char	**word_split;
	int		error_code;

	word_split = split_ws(line);
	if (!word_split)
		return (parse_error("Error malloc"));
	if (!word_split[0])
	{
		free_split(word_split);
		return (0);
	}
	error_code = put_element(word_split, scene);
	free_split(word_split);
	return (error_code);
}
