/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jualissa <jualissa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 11:28:26 by jualissa          #+#    #+#             */
/*   Updated: 2025/10/03 13:04:23 by jualissa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	ft_front(unsigned char *real_dest,
	unsigned const char *real_src, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		real_dest[i] = real_src[i];
		i++;
	}
}

void	*ft_memmove(void *dest, const void *src, size_t len)
{
	unsigned char		*real_dest;
	unsigned const char	*real_src;

	real_dest = (unsigned char *)dest;
	real_src = (unsigned const char *) src;
	if (!dest && !src)
		return (NULL);
	if (real_dest <= real_src)
		ft_front(real_dest, real_src, len);
	else
	{
		while (len > 0)
		{
			len--;
			real_dest[len] = real_src[len];
		}
	}
	return (dest);
}
