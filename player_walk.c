/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_walk.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: makboga <makboga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/04 13:57:19 by makboga           #+#    #+#             */
/*   Updated: 2025/03/21 17:01:41 by makboga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	ft_move_player(t_win *pnc, int x, int y)
{
	if (pnc->map->cb == 0 && pnc->map->mappin[y / 64][x / 64] == 'E')
	{
		pnc->chr->point += 1;
		ft_printf("%d\nYou Win!\n", pnc->chr->point);
		ft_close_game(pnc);
	}
	else if (pnc->map->mappin[y / 64][x / 64] != '1'
				&& pnc->map->mappin[y / 64][x / 64] != 'E')
	{
		pnc->chr->point += 1;
		if (pnc->map->mappin[y / 64][x / 64] == 'C')
			pnc->map->cb -= 1;
		pnc->map->mappin[pnc->chr->l_y / 64][pnc->chr->l_x / 64] = '0';
		pnc->map->mappin[pnc->map->gate_y / 64][pnc->map->gate_x / 64] = 'E';
		pnc->map->mappin[y / 64][x / 64] = 'P';
		pnc->chr->l_x = x;
		pnc->chr->l_y = y;
		ft_printf("Moves:%d\n", pnc->chr->point);
	}
}

int	ft_walk_player(int keycode, void *param)
{
	t_win	*pnc;

	pnc = param;
	if (!pnc || !pnc->chr)
		return (0);
	mlx_clear_window(pnc->mlx, pnc->win);
	if (keycode == 100)
		ft_move_player(pnc, pnc->chr->l_x + 64, pnc->chr->l_y);
	if (keycode == 97)
		ft_move_player(pnc, pnc->chr->l_x - 64, pnc->chr->l_y);
	if (keycode == 119)
		ft_move_player(pnc, pnc->chr->l_x, pnc->chr->l_y - 64);
	if (keycode == 115)
		ft_move_player(pnc, pnc->chr->l_x, pnc->chr->l_y + 64);
	if (keycode == 65307)
	{
		ft_close_game(pnc);
	}
	ft_render_map(pnc);
	return (0);
}

void	find_player(t_map *map, int *px, int *py)
{
	int	i;
	int	j;

	i = -1;
	while (++i < map->h)
	{
		j = -1;
		while (++j < map->w)
		{
			if (map->mappin[i][j] == 'P')
			{
				*px = i;
				*py = j;
				return ;
			}
		}
	}
}

void	check_square_map(t_win *pnc)
{
	int	i;
	int	row_length;

	if (!pnc->map || !pnc->map->mappin)
	{
		ft_printf("Error: Map is invalid!\n");
		ft_free_game(pnc);
		exit(1);
	}
	row_length = ft_strlen(pnc->map->mappin[0]);
	i = 1;
	while (pnc->map->mappin[i])
	{
		if (ft_strlen(pnc->map->mappin[i]) != row_length)
			return ;
		i++;
	}
	if (i == row_length)
	{
		ft_printf("Error: The map is square!\n");
		ft_free_game(pnc);
		exit(1);
	}
}
