/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   merge_sort_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pukchayn <pukchayn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 22:35:12 by pukchayn          #+#    #+#             */
/*   Updated: 2026/12/14 22:37:00 by pukchayn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	copy_array(t_sprite *array, t_sprite *tmp, int start, int end);
static void	merge(t_sprite *sprites, t_sprite *tmp, int start, int end);

static void	copy_array(t_sprite *array, t_sprite *tmp, int start, int end)
{
	int	i;
	int	j;

	i = start;
	j = 0;
	while (i != end)
	{
		array[i] = tmp[j];
		i++;
		j++;
	}
}

static void	merge(t_sprite *sprites, t_sprite *tmp, int start, int end)
{
	int	i;
	int	x;
	int	c;
	int	mid;

	mid = start + ((end - start) / 2);
	x = mid;
	i = start;
	c = 0;
	while (c < (end - start))
	{
		if (i == mid)
			tmp[c] = sprites[x++];
		else if (x == end)
			tmp[c] = sprites[i++];
		else if (sprites[i].forward > sprites[x].forward)
			tmp[c] = sprites[i++];
		else
			tmp[c] = sprites[x++];
		c++;
	}
	copy_array(sprites, tmp, start, end);
}

/*
** sorts sprites[start..end) farthest first, so near sprites are drawn last
** tmp is scratch space for at least (end - start) sprites
*/
void	merge_sort(t_sprite *sprites, int start, int end, t_sprite *tmp)
{
	int	mid;

	if (start >= end || (end - start) <= 1)
		return ;
	mid = start + ((end - start) / 2);
	merge_sort(sprites, start, mid, tmp);
	merge_sort(sprites, mid, end, tmp);
	merge(sprites, tmp, start, end);
	return ;
}
