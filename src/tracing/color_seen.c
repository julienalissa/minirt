/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_seen.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marhuber <marhuber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 16:15:37 by marhuber          #+#    #+#             */
/*   Updated: 2026/12/11 15:58:21 by marhuber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tracing.h"

int		intsect(t_vec *start, t_dir *direction, t_surface *surf, float *res);
t_vec	move(t_vec *start, t_dir *direction, float coeff);
int		lambert_component(t_ctx *ctx, t_point_seen *point, t_color *res);

static void	loop(t_ray *ray, t_surface *surf, float *coeff, t_point_seen *res)
{
	float	candidate;

	while (surf->data)
	{
		if (intsect(&ray->start, &ray->dir, surf, &candidate) == 1)
		{
			if (*coeff == -1.f || candidate < *coeff)
			{
				*coeff = candidate;
				res->surface.data = surf->data;
				res->surface.type = surf->type;
			}
		}
		if (surf->type == SP)
			surf->data = ((t_sp *)(surf->data))->next;
		else if (surf->type == PL)
			surf->data = ((t_pl *)(surf->data))->next;
		else if (surf->type == CY)
			surf->data = ((t_cy *)(surf->data))->next;
	}
}

static int	first_point(t_ctx *ctx, t_dir *direction, t_point_seen *res)
{
	t_ray		ray;
	t_surface	surf;
	float		coeff;

	ray.start = ctx->camera_pos;
	ray.dir = *direction;
	coeff = -1.f;
	surf.data = ctx->spheres;
	surf.type = SP;
	loop(&ray, &surf, &coeff, res);
	surf.data = ctx->planes;
	surf.type = PL;
	loop(&ray, &surf, &coeff, res);
	surf.data = ctx->cylinders;
	surf.type = CY;
	loop(&ray, &surf, &coeff, res);
	if (coeff > -1.f)
	{
		res->point = move(&ctx->camera_pos, direction, coeff);
		return (1);
	}
	return (0);
}

int	what_color(t_surface *surf, t_color *res)
{
	if (surf->type == SP)
		*res = ((t_sp *)(surf->data))->color;
	else if (surf->type == PL)
		*res = ((t_pl *)(surf->data))->color;
	else if (surf->type == CY)
		*res = ((t_cy *)(surf->data))->color;
	else
		return (1);
	return (0);
}

int	color_at_point(t_ctx *ctx, t_point_seen *point, t_dir *dir, t_color *res)
{
	t_color	surf_col;

	(void)dir;
	if (lambert_component(ctx, point, res))
		return (1);
	res->r += ctx->ambient_color.r * ctx->ambient_ratio;
	res->g += ctx->ambient_color.g * ctx->ambient_ratio;
	res->b += ctx->ambient_color.b * ctx->ambient_ratio;
	what_color(&point->surface, &surf_col);
	res->r *= surf_col.r;
	res->g *= surf_col.g;
	res->b *= surf_col.b;
	if (res->r > 1)
		res->r = 1;
	if (res->g > 1)
		res->g = 1;
	if (res->b > 1)
		res->b = 1;
	return (0);
}

int	color_seen(t_ctx *ctx, t_dir *direction, t_color *result)
{
	t_point_seen	point;

	if (first_point(ctx, direction, &point))
	{
		if (color_at_point(ctx, &point, direction, result))
			return (1);
	}
	else
	{
		result->r = 0.f;
		result->g = 0.f;
		result->b = 0.f;
	}
	return (0);
}
