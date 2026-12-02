/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_seen.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marhuber <marhuber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 16:15:37 by marhuber          #+#    #+#             */
/*   Updated: 2026/12/02 11:51:46 by marhuber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../objects.h"
#include "tracing.h"

int		intsect(t_vec *start, t_dir *direction, t_surface *surf, float *res);
t_vec	move(t_vec *start, t_dir *direction, float coeff);

void	loop(t_ray *ray, t_surface *surf, float *coeff, t_point_seen *res)
{
	float	candidate;
	t_sp	*sphere;

	while (surf->data)
	{
		if (intsect(&ray->start, &ray->dir, surf, &candidate) == 1)
		{
			if (*coeff == -1.f || candidate < *coeff)
			{
				*coeff = candidate;
				res->surface = surf;
			}
		}
		if (surf->type == SP)
		{
			sphere = surf->data;
			surf->data = sphere->next;
		}
			// surf->data = ((t_sp *)(surf->data))->next;
		else if (surf->type == PL)
			surf->data = ((t_pl *)(surf->data))->next;
		else if (surf->type == CY)
			surf->data = ((t_cy *)(surf->data))->next;
	}
}

int	first_point(t_ctx *ctx, t_dir *direction, t_point_seen *res)
{
	t_ray		ray;
	t_surface	surf;
	float		coeff;

	ray.start = ctx->camera_pos;
	ray.dir	= *direction;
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

int	color_at_point(t_ctx *ctx, t_point_seen *point, t_dir *dir, t_color *res)
{
	t_surface	*surf;

	(void) ctx;
	(void) dir;
	surf = point->surface;
	if (surf->type == SP)
		*res = ((t_sp *)(surf->data))->color;
	else if (surf->type == PL)
		*res = ((t_pl *)(surf->data))->color;
	else if (surf->type == CY)
		*res = ((t_cy *)(surf->data))->color;
	return (0);
}

int	color_seen(t_ctx *ctx, t_dir *direction, t_color *result)
{
	t_point_seen	point;

	if (first_point(ctx, direction, &point))
	{
		color_at_point(ctx, &point, direction, result);
	}
	else
	{
		(void) ctx;// just ambient lighting  
	}
	return (0);
}
