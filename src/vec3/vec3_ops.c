/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec3_ops.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marhuber <marhuber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:59:59 by marhuber          #+#    #+#             */
/*   Updated: 2026/12/04 18:10:52 by marhuber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

void	factor(t_vec *vector, float factor)
{
	vector->x *= factor;
	vector->y *= factor;
	vector->z *= factor;
}

t_vec	difference(t_vec *minuend, t_vec *substrahend)
{
	t_vec	res;

	res.x = minuend->x - substrahend->x;
	res.y = minuend->y - substrahend->y;
	res.z = minuend->z - substrahend->z;
	return (res);
}

float	scalar_pr(t_vec *a, t_vec *b)
{
	return (a->x * b->x + a->y * b->y + a->z * b->z);
}

double	vec_length(t_vec v)
{
	return (sqrt(scalar_pr(&v, &v)));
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
