/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clear_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thacharo <thacharo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 15:00:00 by thacharo          #+#    #+#             */
/*   Updated: 2026/12/10 15:00:00 by thacharo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	clear_bonus(t_bonus *b)
{
	if (b->sprite_texture)
	{
		mlx_delete_texture(b->sprite_texture);
		b->sprite_texture = NULL;
	}
	free(b->sprites);
	b->sprites = NULL;
	free(b->tmp);
	b->tmp = NULL;
	b->sprite_amount = 0;
}

void	error_exit_bonus(t_bonus *b, const char *msg)
{
	clear_bonus(b);
	error_exit(&b->game, msg);
}
