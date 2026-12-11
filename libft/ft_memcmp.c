/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 11:28:13 by jualissa          #+#    #+#             */
/*   Updated: 2025/09/30 18:11:06 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t len)
{
	unsigned char	*real_s1;
	unsigned char	*real_s2;
	size_t			i;

	i = 0;
	real_s1 = (unsigned char *)s1;
	real_s2 = (unsigned char *)s2;
	while (i < len)
	{
		if (real_s1[i] != real_s2[i])
			return (real_s1[i] - real_s2[i]);
		i++;
	}
	return (0);
}
