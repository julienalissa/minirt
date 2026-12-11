/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   objects.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marhuber <marhuber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:32 by marhuber          #+#    #+#             */
/*   Updated: 2026/12/04 19:37:37 by marhuber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef OBJECTS_H
# define OBJECTS_H

typedef struct s_color
{
	float	r;
	float	g;
	float	b;
}		t_color;

typedef struct s_vec
{
	double	x;
	double	y;
	double	z;
}	t_vec;

typedef struct s_sphere
{
	t_vec			center;
	double			diameter;
	double			radius_sq; // ajouter cela
	t_color			color;
	struct s_sphere	*next;
}	t_sphere;

typedef struct s_plane
{
	t_vec			point;
	t_vec			normal;
	t_color			color;
	struct s_plane	*next;
}	t_plane;

typedef struct s_cylinder
{
	t_vec				center;
	t_vec				axis;
	double				diameter;
	double				radius_sq; // ajouter cela
	double				height;
	double				half_height; //ajouter cela
	t_color				color;
	struct s_cylinder	*next;
}	t_cylinder;

typedef struct s_scene
{
	int			has_ambient;
	double		ambient_ratio;
	t_color		ambient_color;

	int			has_camera;
	t_vec		camera_pos;
	t_vec		camera_dir;
	double		camera_fov;

	int			has_light;
	t_vec		light_pos;
	double		light_ratio;
	t_color		light_color;

	t_sphere	*spheres;
	t_plane		*planes;
	t_cylinder	*cylinders;
}	t_scene;

#endif