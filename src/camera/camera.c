/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:34:31 by jualissa          #+#    #+#             */
/*   Updated: 2026/12/22 13:34:31 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static t_vec	camera_right(t_vec forward)
{
	t_vec	world_up;
	t_vec	right;

	world_up.x = 0;
	world_up.y = 0;
	world_up.z = 1;
	if (fabs(forward.x) < 0.001 && fabs(forward.y) < 0.001)
	{
		world_up.z = 0;
		world_up.x = 1;
	}
	right = vec_cross(forward, world_up);
	right = vec_normalize(right);
	return (right);
}

t_camera	init_camera(t_scene *scene)
{
	t_camera	cam;
	double		fov_rad;

	cam.origin = scene->camera_pos;
	cam.forward = scene->camera_dir;
	cam.right = camera_right(cam.forward);
	cam.up = vec_cross(cam.right, cam.forward);
	fov_rad = scene->camera_fov * M_PI / 180.0;
	cam.half_width = tan(fov_rad / 2.0);
	cam.half_height = cam.half_width * ((double)WIN_HEIGHT / (double)WIN_WIDTH);
	return (cam);
}

t_ray	ray_camera(t_camera *cam, int x, int y)
{
	t_ray	ray;
	double	u;
	double	v;
	t_vec	offset_right;
	t_vec	offset_up;

	u = (2.0 * (x + 0.5) / WIN_WIDTH) - 1.0;
	v = 1.0 - (2.0 * (y + 0.5) / WIN_HEIGHT);
	offset_right = vec_scale(cam->right, u * cam->half_width);
	offset_up = vec_scale(cam->up, v * cam->half_height);
	ray.origin = cam->origin;
	ray.direction = vec_add(cam->forward, vec_add(offset_right, offset_up));
	ray.direction = vec_normalize(ray.direction);
	return (ray);
}
