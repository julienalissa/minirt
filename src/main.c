/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marhuber <marhuber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 20:00:27 by marhuber          #+#    #+#             */
/*   Updated: 2026/12/04 23:10:57 by marhuber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "objects.h"
#include <stdio.h>

int	color_seen(t_scene *ctx, t_vec *direction, t_color *result);

static void	free_global(t_global *global)
{
	free_scene(&global->scene);
}

static void	test(t_global *global)
{
	t_color	result;
	char	*str;

	str = "The color of the object seen by the camera (center) is";
	color_seen(&global->scene, &global->scene.camera_dir, &result);
	printf("%s:\n %f, %f, %f.\n", str, result.r, result.g, result.b);
}

int	main(int argc, char **argv)
{
	t_global	global;

	if (argc != 2)
	{
		printf("Error\n ! should be : ./miniRT scene.rt\n");
		return (1);
	}
	ft_bzero(&global, sizeof(global));
	if (parse_scene(argv[1], &global.scene) != 0)
		return (1);
	test(&global);
	free_global(&global);
	return (0);
}
