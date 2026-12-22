/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:33:28 by jualissa          #+#    #+#             */
/*   Updated: 2026/12/22 13:33:28 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# include <stdlib.h>
# include <stdio.h>
# include <fcntl.h>
# include <math.h>
# include "../libft/libft.h"
# include "../get_next_line/get_next_line.h"
# include "../minilibx-linux/mlx.h"
# include <X11/X.h>
# include <X11/keysym.h>

# define WIN_WIDTH 800
# define WIN_HEIGHT 600

# define COORD_LIMIT 1000000.0
# define MIN_SIZE 0.000001

# include "objects.h"

typedef struct s_ray
{
	t_vec	origin;
	t_vec	direction;
}	t_ray;

typedef struct s_camera
{
	t_vec	origin;
	t_vec	forward;
	t_vec	right;
	t_vec	up;
	double	half_width;
	double	half_height;
}	t_camera;

typedef struct s_image
{
	void	*img;
	char	*data;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}	t_image;

typedef struct s_global
{
	t_scene	scene;
	void	*mlx;
	void	*window;
	void	*image;
}	t_global;

int			parse_scene(char *filename, t_scene *scene);
int			split_line_and_put_element(char *line, t_scene *scene);
int			check_rt_file(char *filename);
int			check_mandatory_elements(t_scene *scene);
int			parse_error(char *msg);
char		**split_ws(char *s);
void		free_split(char **tab);
int			parse_double(char *str, double min, double max, double *out);
int			parse_vector(char *str, double min, double max, t_vec *vec);
int			parse_color(char *str, t_color *color);
int			parse_orientation(char *str, t_vec *vec);
void		free_scene(t_scene *scene);
t_vec		vec_add(t_vec a, t_vec b);
t_vec		vec_sub(t_vec a, t_vec b);
t_vec		vec_scale(t_vec v, double t);
double		vec_dot(t_vec a, t_vec b);
t_vec		vec_cross(t_vec a, t_vec b);
double		vec_length(t_vec v);
t_vec		vec_normalize(t_vec v);
t_camera	init_camera(t_scene *scene);
t_ray		ray_camera(t_camera *cam, int x, int y);
int			color_seen(t_scene *scene, t_vec *direction, t_color *result);
int			render(t_global *global);
void		add_sphere_back(t_scene *scene, t_sphere *sp);
void		add_plane_back(t_scene *scene, t_plane *pl);
void		add_cylinder_back(t_scene *scene, t_cylinder *cy);
int			parse_ambient(char **word_split, t_scene *scene);
int			parse_camera(char **word_split, t_scene *scene);
int			parse_light(char **word_split, t_scene *scene);
int			parse_sphere(char **word_split, t_scene *scene);
int			parse_plane(char **word_split, t_scene *scene);
int			parse_cylinder(char **word_split, t_scene *scene);

#endif
