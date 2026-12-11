<<<<<<< HEAD:includes/minirt.h
#ifndef MINIRT_H
# define MINIRT_H

# include <stdlib.h>
# include <stdio.h>
# include <fcntl.h>
# include <math.h>
# include <X11/X.h>
# include <X11/keysym.h>
# include "../libft/libft.h"
# include "../get_next_line/get_next_line.h"
# include "../minilibx-linux/mlx.h"


# define WIN_WIDTH 800
# define WIN_HEIGHT 600

# define COORD_LIMIT 1000000.0
# define MIN_SIZE 0.000001


# ifndef M_PI
#  define M_PI 3.14159265358979323846
# endif

typedef struct s_vec
{
	double	x;
	double	y;
	double	z;
}	t_vec;

typedef struct s_color
{
	float	r;
	float	g;
	float	b;
}	t_color;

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

typedef struct s_sphere
{
	t_vec			center;
	double			diameter;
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
	double				height;
	t_color				color;
	struct s_cylinder	*next;
}	t_cylinder;

typedef struct s_scene
{
	int		has_ambient;
	double	ambient_ratio;
	t_color	ambient_color;

	int		has_camera;
	t_vec	camera_pos;
	t_vec	camera_dir;
	double	camera_fov;

	int		has_light;
	t_vec	light_pos;
	double	light_ratio;
	t_color	light_color;

	t_sphere	*spheres;
	t_plane		*planes;
	t_cylinder	*cylinders;
}	t_scene;

typedef struct s_global
{
	t_scene	scene;
	void	*mlx;
	void	*window;
	void	*image;
}	t_global;

int		parse_scene(char *filename, t_scene *scene);
int		split_line_and_put_element(char *line, t_scene *scene);
int		parse_error(char *msg);
char	**split_ws(char *s);
void	free_split(char **tab);
int		parse_double(char *str, double min, double max, double *out);
int		parse_vector(char *str, double min, double max, t_vec *vec);
int		parse_color(char *str, t_color *color);
int		parse_orientation(char *str, t_vec *vec);
void	free_scene(t_scene *scene);

t_vec	vec_add(t_vec a, t_vec b);
t_vec	vec_sub(t_vec a, t_vec b);
t_vec	vec_scale(t_vec v, double t);
double	vec_dot(t_vec a, t_vec b);
t_vec	vec_cross(t_vec a, t_vec b);
double	vec_length(t_vec v);
t_vec	vec_normalize(t_vec v);

t_camera	init_camera(t_scene *scene);
t_ray		ray_camera(t_camera *cam, int x, int y);

void	add_sphere_back(t_scene *scene, t_sphere *sp);
void	add_plane_back(t_scene *scene, t_plane *pl);
void	add_cylinder_back(t_scene *scene, t_cylinder *cy);

int		parse_ambient(char **word_split, t_scene *scene);
int		parse_camera(char **word_split, t_scene *scene);
int		parse_light(char **word_split, t_scene *scene);
int		parse_sphere(char **word_split, t_scene *scene);
int		parse_plane(char **word_split, t_scene *scene);
int		parse_cylinder(char **word_split, t_scene *scene);

#endif
=======
#ifndef MINIRT_H
# define MINIRT_H

# include <stdlib.h>
# include <stdio.h>
# include <fcntl.h>
# include <math.h>
# include "..//libft/libft.h"
# include "../get_next_line/get_next_line.h"


# define WIN_WIDTH 800
# define WIN_HEIGHT 600

# define COORD_LIMIT 1000000.0
# define MIN_SIZE 0.000001

# include "objects.h"

typedef struct s_global
{
	t_scene	scene;
	void	*mlx;
	void	*window;
	void	*image;
}	t_global;

int		parse_scene(char *filename, t_scene *scene);
int		split_line_and_put_element(char *line, t_scene *scene);
int		parse_error(char *msg);
char	**split_ws(char *s);
void	free_split(char **tab);
int		parse_double(char *str, double min, double max, double *out);
int		parse_vector(char *str, double min, double max, t_vec *vec);
int		parse_color(char *str, t_color *color);
int		parse_orientation(char *str, t_vec *vec);
void	free_scene(t_scene *scene);

double	vec_length(t_vec v);
t_vec	vec_normalize(t_vec v);

void	add_sphere_back(t_scene *scene, t_sphere *sp);
void	add_plane_back(t_scene *scene, t_plane *pl);
void	add_cylinder_back(t_scene *scene, t_cylinder *cy);

int		parse_ambient(char **word_split, t_scene *scene);
int		parse_camera(char **word_split, t_scene *scene);
int		parse_light(char **word_split, t_scene *scene);
int		parse_sphere(char **word_split, t_scene *scene);
int		parse_plane(char **word_split, t_scene *scene);
int		parse_cylinder(char **word_split, t_scene *scene);

#endif
>>>>>>> mario-clean-up:src/minirt.h
