#include "minirt.h"

int	parse_vector(char *str, double min, double max, t_vec *vec)
{
	char	**parts;
	int		error_code;

	parts = ft_split(str, ',');
	if (!parts)
		return (parse_error("Error malloc"));
	if (!parts[0] || !parts[1] || !parts[2] || parts[3])
	{
		free_split(parts);
		return (-1);
	}
	error_code = parse_double(parts[0], min, max, &vec->x);
	if (error_code == 0)
		error_code = parse_double(parts[1], min, max, &vec->y);
	if (error_code == 0)
		error_code = parse_double(parts[2], min, max, &vec->z);
	free_split(parts);
	return (error_code);
}


int	parse_color(char *str, t_color *color)
{
	int	error_code;

	error_code = parse_vector(str, 0.0, 255.0, color);
	if (error_code != 0)
		return (error_code);
	color->x = color->x / 255.0;
	color->y = color->y / 255.0;
	color->z = color->z / 255.0;
	return (0);
}

/*
** Pour les vecteurs "normalises" du .rt (normale, axe, direction) :
** intervalle [-1,1], vecteur non nul (sinon division par zero),
** puis normalisation forcee : longueur 1 garantie meme si le
** fichier n'est pas parfait (ex: 0.9,0.9,0.9 est accepte et corrige).
*/
int	parse_orientation(char *str, t_vec *vec)
{
	int	error_code;

	error_code = parse_vector(str, -1.0, 1.0, vec);
	if (error_code != 0)
		return (error_code);
	if (vec_length(*vec) < 0.000001)
		return (-1);
	*vec = vec_normalize(*vec);
	return (0);
}
