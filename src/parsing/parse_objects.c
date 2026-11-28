#include "minirt.h"

/* sp 0,0,20 12.6 255,0,0 */
static int	fill_sphere(char **w, t_sphere *sp)
{
	if (parse_vector(w[1], -COORD_LIMIT, COORD_LIMIT, &sp->center) != 0)
		return (parse_error("sphere: invalid center"));
	if (parse_double(w[2], MIN_SIZE, COORD_LIMIT, &sp->diameter) != 0)
		return (parse_error("sphere: invalid diameter (must be > 0)"));
	if (parse_color(w[3], &sp->color) != 0)
		return (parse_error("sphere: invalid color"));
	return (0);
}

int	parse_sphere(char **word_split, t_scene *scene)
{
	t_sphere	*sp;

	if (!word_split[1] || !word_split[2] || !word_split[3] || word_split[4])
		return (parse_error("sphere: expected: sp <x,y,z> <diameter> <R,G,B>"));
	sp = malloc(sizeof(t_sphere));
	if (!sp)
		return (parse_error("Error malloc"));
	sp->next = NULL;
	if (fill_sphere(word_split, sp) != 0)
	{
		free(sp);
		return (-1);
	}
	add_sphere_back(scene, sp);
	return (0);
}

/* pl 0,0,-10 0,1,0 0,0,225 */
static int	fill_plane(char **w, t_plane *pl)
{
	if (parse_vector(w[1], -COORD_LIMIT, COORD_LIMIT, &pl->point) != 0)
		return (parse_error("plane: invalid point"));
	if (parse_orientation(w[2], &pl->normal) != 0)
		return (parse_error("plane: invalid normal vector"));
	if (parse_color(w[3], &pl->color) != 0)
		return (parse_error("plane: invalid color"));
	return (0);
}

int	parse_plane(char **word_split, t_scene *scene)
{
	t_plane	*pl;

	if (!word_split[1] || !word_split[2] || !word_split[3] || word_split[4])
		return (parse_error("plane: expected: pl <x,y,z> <normal> <R,G,B>"));
	pl = malloc(sizeof(t_plane));
	if (!pl)
		return (parse_error("Error malloc"));
	pl->next = NULL;
	if (fill_plane(word_split, pl) != 0)
	{
		free(pl);
		return (-1);
	}
	add_plane_back(scene, pl);
	return (0);
}
