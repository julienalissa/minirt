#include "minirt.h"

/* A 0.2 255,255,255 */
int	parse_ambient(char **word_split, t_scene *scene)
{
	if (scene->has_ambient)
		return (parse_error("ambient light (A) defined twice"));
	if (!word_split[1] || !word_split[2] || word_split[3])
		return (parse_error("ambient: expected: A <ratio> <R,G,B>"));
	if (parse_double(word_split[1], 0.0, 1.0, &scene->ambient_ratio) != 0)
		return (parse_error("ambient: invalid ratio [0.0,1.0]"));
	if (parse_color(word_split[2], &scene->ambient_color) != 0)
		return (parse_error("ambient: invalid color"));
	scene->has_ambient = 1;
	return (0);
}

/* C -50,0,20 0,0,1 70 */
int	parse_camera(char **word_split, t_scene *scene)
{
	if (scene->has_camera)
		return (parse_error("camera (C) defined twice"));
	if (!word_split[1] || !word_split[2] || !word_split[3] || word_split[4])
		return (parse_error("camera: expected: C <x,y,z> <dir> <fov>"));
	if (parse_vector(word_split[1], -COORD_LIMIT, COORD_LIMIT,
			&scene->camera_pos) != 0)
		return (parse_error("camera: invalid position"));
	if (parse_orientation(word_split[2], &scene->camera_dir) != 0)
		return (parse_error("camera: invalid orientation vector"));
	if (parse_double(word_split[3], 0.0, 180.0, &scene->camera_fov) != 0)
		return (parse_error("camera: invalid fov [0,180]"));
	scene->has_camera = 1;
	return (0);
}

/* L -40,50,0 0.6 10,0,255  (couleur lue mais inutilisee en obligatoire) */
int	parse_light(char **word_split, t_scene *scene)
{
	if (scene->has_light)
		return (parse_error("light (L) defined twice"));
	if (!word_split[1] || !word_split[2] || !word_split[3] || word_split[4])
		return (parse_error("light: expected: L <x,y,z> <ratio> <R,G,B>"));
	if (parse_vector(word_split[1], -COORD_LIMIT, COORD_LIMIT,
			&scene->light_pos) != 0)
		return (parse_error("light: invalid position"));
	if (parse_double(word_split[2], 0.0, 1.0, &scene->light_ratio) != 0)
		return (parse_error("light: invalid brightness [0.0,1.0]"));
	if (parse_color(word_split[3], &scene->light_color) != 0)
		return (parse_error("light: invalid color"));
	scene->has_light = 1;
	return (0);
}
