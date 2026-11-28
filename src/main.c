#include "minirt.h"

int	main(int argc, char **argv)
{
	t_scene	scene;

	if (argc != 2)
	{
		printf("Error\n ! Use : ./miniRT scene.rt\n");
		return (1);
	}
	if (parse_scene(argv[1], &scene) != 0)
		return (1);
	printf("Parse est bon\n");
	free_scene(&scene);
	return (0);
}
