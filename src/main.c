#include "minirt.h"
#include "objects.h"
#include <stdio.h>

int	color_seen(t_scene *ctx, t_vec *direction, t_color *result);

static void	free_global(t_global *global)
{
	free_scene(&global->scene);
}

static void test(t_global *global)
{
	t_color		result;

	result = global->scene.spheres->color;
	printf("Color first sphere is: %d, %d, %d.\n", result.r, result.g, result.b);
	result = global->scene.spheres->next->color;
	printf("Color first sphere is: %d, %d, %d.\n", result.r, result.g, result.b);
	color_seen(&global->scene, &global->scene.camera_dir, &result);
	printf("Color seen is: %d, %d, %d.\n", result.r, result.g, result.b);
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
	test(&global);
	free_global(&global);
	return (0);
}
