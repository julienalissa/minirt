/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 11:27:57 by jualissa          #+#    #+#             */
/*   Updated: 2025-09-30 11:27:57 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstnew(void *content)
{
	t_list	*new_t_list;

	if (!content)
		return (NULL);
	new_t_list = malloc(sizeof(t_list));
	if (!new_t_list)
		return (NULL);
	new_t_list->content = content;
	new_t_list->next = NULL;
	return (new_t_list);
}
