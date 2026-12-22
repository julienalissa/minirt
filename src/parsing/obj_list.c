/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   obj_list.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:35:10 by jualissa          #+#    #+#             */
/*   Updated: 2026/12/22 13:35:11 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	add_sphere_back(t_scene *scene, t_sphere *sp)
{
	t_sphere	*last;

	if (!scene->spheres)
	{
		scene->spheres = sp;
		return ;
	}
	last = scene->spheres;
	while (last->next)
		last = last->next;
	last->next = sp;
}

void	add_plane_back(t_scene *scene, t_plane *pl)
{
	t_plane	*last;

	if (!scene->planes)
	{
		scene->planes = pl;
		return ;
	}
	last = scene->planes;
	while (last->next)
		last = last->next;
	last->next = pl;
}

void	add_cylinder_back(t_scene *scene, t_cylinder *cy)
{
	t_cylinder	*last;

	if (!scene->cylinders)
	{
		scene->cylinders = cy;
		return ;
	}
	last = scene->cylinders;
	while (last->next)
		last = last->next;
	last->next = cy;
}
