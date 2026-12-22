/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_scene.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:35:29 by jualissa          #+#    #+#             */
/*   Updated: 2026/12/22 13:35:30 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	read_rt_file(int fd, t_scene *scene)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		if (split_line_and_put_element(line, scene) != 0)
		{
			free(line);
			return (-1);
		}
		free(line);
		line = get_next_line(fd);
	}
	return (0);
}

int	parse_scene(char *filename, t_scene *scene)
{
	int	fd;
	int	error_code;

	if (check_rt_file(filename) != 0)
		return (-1);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (parse_error("cant open the file .rt"));
	ft_bzero(scene, sizeof(t_scene));
	error_code = read_rt_file(fd, scene);
	close(fd);
	if (error_code == 0)
		error_code = check_mandatory_elements(scene);
	if (error_code != 0)
		free_scene(scene);
	return (error_code);
}
