#include "minirt.h"

static void	free_global(t_global *global)
{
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
	printf("Parse est bon\n"); //effacer plus tard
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
