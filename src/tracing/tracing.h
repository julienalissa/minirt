/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tracing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marhuber <marhuber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 17:32:14 by marhuber          #+#    #+#             */
/*   Updated: 2026/12/01 07:25:00 by marhuber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TRACING_H
# define TRACING_H

# include "../objects.h"

float	scalar_pr(t_vec *a, t_vec *b);

typedef t_vec t_dir;
typedef t_scene t_ctx;
typedef t_sphere t_sp;
typedef t_plane t_pl;
typedef t_cylinder t_cy;



typedef enum e_surface_type
{
	SP,
	PL,
	CY,
}	t_surface_type;

/**
* This is a generalized surface element
* @param data points at an instance of t_sp, t_pl or t_cy
* @param type indicates which one of those it is
*/
typedef struct s_surface_type
{
	void			*data;
	t_surface_type	type;
}	t_surface;

typedef struct s_ray
{
	t_vec	start;
	t_dir	dir;
}			t_ray;


typedef struct s_point_seen
{
	t_vec			point;
	t_surface		*surface;
}					t_point_seen;

#endif