#include "minirt.h"

static void	free_global(t_global *global)
{
	free_scene(&global->scene);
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
	free_global(&global);
	return (0);
}
