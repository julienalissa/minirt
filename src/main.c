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

static void	free_global(t_global *global)
{
	if (global->image)
		mlx_destroy_image(global->mlx, global->image);
	if (global->window)
		mlx_destroy_window(global->mlx, global->window);
	if (global->mlx)
	{
		mlx_destroy_display(global->mlx);
		free(global->mlx);
	}
	free_scene(&global->scene);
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

static int	init_mlx(t_global *global)
{
	global->mlx = mlx_init();
	if (!global->mlx)
	{
		printf("Error\nmlx error");
		free_global(global);
		return (1);
	}
	global->window = mlx_new_window(global->mlx, WIN_WIDTH,
			WIN_HEIGHT, "miniRT");
	if (!global->window)
	{
		printf("Error\nmlx error\n");
		free_global(global);
		return (1);
	}
	return (0);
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
	if (init_mlx(&global) != 0)
		return (1);
	if (render(&global))
	{
		printf("Error\nrender error\n");
		free_global(&global);
		return (1);
	}
	mlx_hook(global.window, KeyPress, KeyPressMask, key_press, &global);
	mlx_hook(global.window, DestroyNotify, 0, close_window, &global);
	mlx_loop(global.mlx);
	free_global(&global);
	return (0);
}
