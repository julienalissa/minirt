/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lambert.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marhuber <marhuber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 09:37:34 by marhuber          #+#    #+#             */
/*   Updated: 2026/12/12 10:19:30 by marhuber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "tracing.h"

int		direction_a2b(t_vec *point_a, t_vec *point_b, t_vec *res);
t_vec	difference(t_vec *minuend, t_vec *substrahend);
void	factor(t_vec *vector, float factor);
int		create_dir(t_vec *vector, t_vec *res);
void	putendl_err(char *s);

int		intsect(t_vec *start, t_dir *direction, t_surface *surf, float *res);

static void	loop(t_ray *ray, t_surface *surf, float *coeff)
{
	float	candidate;

	while (surf->data)
	{
		if (intsect(&ray->start, &ray->dir, surf, &candidate) == 1)
		{
			if (*coeff == -1.f || candidate < *coeff)
				*coeff = candidate;
		}
		if (surf->type == SP)
			surf->data = ((t_sp *)(surf->data))->next;
		else if (surf->type == PL)
			surf->data = ((t_pl *)(surf->data))->next;
		else if (surf->type == CY)
			surf->data = ((t_cy *)(surf->data))->next;
	}
}

static float	first_point(t_ctx *ctx, t_vec *start, t_dir *direction)
{
	t_ray		ray;
	t_surface	surf;
	float		coeff;

	ray.start = *start;
	ray.dir = *direction;
	coeff = -1.f;
	surf.data = ctx->spheres;
	surf.type = SP;
	loop(&ray, &surf, &coeff);
	surf.data = ctx->planes;
	surf.type = PL;
	loop(&ray, &surf, &coeff);
	surf.data = ctx->cylinders;
	surf.type = CY;
	loop(&ray, &surf, &coeff);
	return (coeff);
}

void	flip_if_need(t_vec *camera_pos, t_vec *point, t_vec *res)
{
	t_vec		vector;

	vector = difference(camera_pos, point);
	if (scalar_pr(&vector, res) < 0)
		factor(res, -1.f);
}

int	normal_at_point(t_vec *camera_pos, t_point_seen *point_seen, t_vec *res)
{
	t_surface	*surf;
	t_vec		*point;
	t_vec		vector;
	int			e;

	surf = &point_seen->surface;
	point = &point_seen->point;
	if (surf->type == SP)
		e = direction_a2b(&((t_sp *)surf->data)->center, point, res);
	if (surf->type == PL)
	{
		*res = ((t_pl *)surf->data)->normal;
		e = 0;
	}
	if (surf->type == CY)
	{
		*res = difference(point, &((t_cy *)(surf->data))->center);
		vector = ((t_cy *)(surf->data))->axis;
		factor(&vector, scalar_pr(&vector, res));
		*res = difference(res, &vector);
		e = create_dir(res, res);
	}
	flip_if_need(camera_pos, point, res);
	return (e);
}

int	lambert_component(t_ctx *ctx, t_point_seen *point, t_color *res)
{
	t_dir	normal;
	t_vec	from_light;
	float	cos;

	res->r = 0.f;
	res->g = 0.f;
	res->b = 0.f;
	if (!ctx->has_light)
		return (0);
	from_light = difference(&point->point, &ctx->light_pos);
	cos = sqrt(scalar_pr(&from_light, &from_light));
	if (cos == 0.f)
		return (putendl_err("light is on one of the surfaces"), 1);
	factor(&from_light, 1 / cos);
	if (first_point(ctx, &ctx->light_pos, &from_light) < cos - 0.001f)
		return (0);
	if (normal_at_point(&ctx->camera_pos, point, &normal))
		return (1);
	cos = -scalar_pr(&normal, &from_light);
	if (cos < 0)
		cos = 0;
	res->r = cos * ctx->light_color.r * ctx->light_ratio;
	res->g = cos * ctx->light_color.g * ctx->light_ratio;
	res->b = cos * ctx->light_color.b * ctx->light_ratio;
	return (0);
}
