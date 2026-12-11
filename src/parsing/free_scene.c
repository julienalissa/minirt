#include "minirt.h"

void	free_scene(t_scene *scene)
{
	t_sphere	*sp;
	t_plane		*pl;
	t_cylinder	*cy;

	while (scene->spheres)
	{
		sp = scene->spheres->next;
		free(scene->spheres);
		scene->spheres = sp;
	}
	while (scene->planes)
	{
		pl = scene->planes->next;
		free(scene->planes);
		scene->planes = pl;
	}
	while (scene->cylinders)
	{
		cy = scene->cylinders->next;
		free(scene->cylinders);
		scene->cylinders = cy;
	}
}
