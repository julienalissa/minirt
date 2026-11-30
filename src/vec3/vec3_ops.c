#include "../minirt.h"

double	vec_length(t_vec v)
{
	double	squared;

	squared = v.x * v.x + v.y * v.y + v.z * v.z;
	return (sqrt(squared));
}

t_vec	vec_normalize(t_vec v)
{
	double	len;
	t_vec	res;

	len = vec_length(v);
	res.x = v.x / len;
	res.y = v.y / len;
	res.z = v.z / len;
	return (res);
}
