/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 11:28:08 by jualissa          #+#    #+#             */
/*   Updated: 2025/09/30 18:10:56 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *str, int c, size_t len)
{
	unsigned char	*real_str;
	unsigned char	real_c;
	size_t			i;

	real_str = (unsigned char *)str;
	real_c = (unsigned char)c;
	i = 0;
	while (i < len)
	{
		if (real_str[i] == real_c)
			return ((void *)&real_str[i]);
		i++;
	}
	return (NULL);
}
