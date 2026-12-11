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
#include <stdio.h>

int	color_seen(t_scene *ctx, t_vec *direction, t_color *result);

static void	free_global(t_global *global)
{
	free_scene(&global->scene);
	if (global->window)
		mlx_destroy_window(global->mlx, global->window);
	if (global->mlx)
	{
		mlx_destroy_display(global->mlx);
		free(global->mlx);
	}
}

static int	close_window(t_global *global)
{
	mlx_loop_end(global->mlx);
	return (0);
}

static int	key_press(int key, t_global *global)
{
	if (key == XK_Escape)
		return (close_window(global));
	return (0);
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
	global.mlx = mlx_init();
	if (!global.mlx)
	{
		printf("Error\nmlx error");
		free_global(&global);
		return (1);
	}
	global.window = mlx_new_window(global.mlx, WIN_WIDTH, WIN_HEIGHT, "miniRT");
	if (!global.window)
	{
		printf("Error\nmlx error\n");
		free_global(&global);
		return (1);
	}
	mlx_hook(global.window, KeyPress, KeyPressMask, key_press, &global);
	mlx_hook(global.window, DestroyNotify, 0, close_window, &global);
	mlx_loop(global.mlx);
	free_global(&global);
	return (0);
}
