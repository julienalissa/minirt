/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lambert.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marhuber <marhuber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 09:37:34 by marhuber          #+#    #+#             */
/*   Updated: 2026/12/11 15:13:02 by marhuber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tracing.h"

int		direction_a2b(t_vec *point_a, t_vec *point_b, t_vec *res);
t_vec	difference(t_vec *minuend, t_vec *substrahend);
void	factor(t_vec *vector, float factor);
int		create_dir(t_vec *vector, t_vec *res);
void	putendl_err(char *s);

int	normal_at_point(t_vec *camera_pos, t_point_seen *point_seen, t_vec *res)
{
	t_surface	*surf;
	t_vec		*point;
	t_vec		vector;

	surf = &point_seen->surface;
	point = &point_seen->point;
	if (surf->type == SP)
		return (direction_a2b(&((t_sp *)surf->data)->center, point, res));
	if (surf->type == PL)
	{
		vector = difference(camera_pos, point);
		*res = ((t_pl *)surf->data)->normal;
		if (scalar_pr(&vector, res) < 0)
			factor(res, -1.f);
		return (0);
	}
	if (surf->type == CY)
	{
		*res = difference(point, &((t_cy *)(surf->data))->center);
		vector = ((t_cy *)(surf->data))->axis;
		factor(&vector, scalar_pr(&vector, res));
		*res = difference(res, &vector);
		return (create_dir(res, res));
	}
	return (1);
}

int	lambert_component(t_ctx *ctx, t_point_seen *point, t_color *res)
{
	t_dir	normal;
	t_dir	to_light;
	float	cos;

	if (!ctx->has_light)
	{
		res->r = 0.f;
		res->g = 0.f;
		res->b = 0.f;
	}
	if (normal_at_point(&ctx->camera_pos, point, &normal))
		return (1);
	if (direction_a2b(&point->point, &ctx->light_pos, &to_light))
		return (putendl_err("light is on one of the surfaces"), 1);
	cos = scalar_pr(&normal, &to_light);
	if (cos < 0)
		cos = 0;
	res->r = cos * ctx->light_color.r * ctx->light_ratio;
	res->g = cos * ctx->light_color.g * ctx->light_ratio;
	res->b = cos * ctx->light_color.b * ctx->light_ratio;
	return (0);
}
