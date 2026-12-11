/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 11:29:42 by jualissa          #+#    #+#             */
/*   Updated: 2025/10/03 13:04:35 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *str, int c)
{
	size_t	i;

	i = ft_strlen(str);
	if (!(unsigned char)c)
		return ((char *)&str[i]);
	while (i > 0)
	{
		i--;
		if (str[i] == (unsigned char)c)
			return ((char *)&str[i]);
	}
	return (NULL);
}
