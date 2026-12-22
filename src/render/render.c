/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:35:39 by jualissa          #+#    #+#             */
/*   Updated: 2026/12/22 13:35:39 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	color_to_int(t_color *color)
{
	int	r;
	int	g;
	int	b;
	int	value;

	r = (int)(color->r * 255.0f);
	g = (int)(color->g * 255.0f);
	b = (int)(color->b * 255.0f);
	value = r * 65536 + g * 256 + b;
	return (value);
}

static void	put_pixel(t_image *img, int x, int y, int color)
{
	int	offset;

	offset = y * img->line_length + x * (img->bits_per_pixel / 8);
	*(int *)(img->data + offset) = color;
}

static int	render_line(t_global *global, t_image *img, t_camera *cam, int y)
{
	t_ray	ray;
	t_color	color;
	int		x;

	x = 0;
	while (x < WIN_WIDTH)
	{
		ray = ray_camera(cam, x, y);
		if (color_seen(&global->scene, &ray.direction, &color))
			return (1);
		put_pixel(img, x, y, color_to_int(&color));
		x++;
	}
	return (0);
}

int	render(t_global *global)
{
	t_image		img;
	t_camera	cam;
	int			y;

	img.img = mlx_new_image(global->mlx, WIN_WIDTH, WIN_HEIGHT);
	if (!img.img)
		return (1);
	img.data = mlx_get_data_addr(img.img, &img.bits_per_pixel,
			&img.line_length, &img.endian);
	global->image = img.img;
	cam = init_camera(&global->scene);
	y = 0;
	while (y < WIN_HEIGHT)
	{
		if (render_line(global, &img, &cam, y))
			return (1);
		y++;
	}
	mlx_put_image_to_window(global->mlx, global->window, img.img, 0, 0);
	return (0);
}
