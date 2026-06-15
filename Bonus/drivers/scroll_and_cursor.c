/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scroll_and_cursor.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncardozo <ncardozo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 23:18:05 by ncardozo          #+#    #+#             */
/*   Updated: 2026/03/30 23:01:16 by ncardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/bonus_includes.h"

static uint32_t	g_scroll_delay_cycles;

static void	scroll_pause(uint32_t cycles)
{
	volatile uint32_t	i;

	i = 0;
	while (i < cycles)
		i++;
}

void	vga_set_scroll_delay(uint32_t cycles)
{
	g_scroll_delay_cycles = cycles;
}

void	vga_scroll_if_needed(void)
{
	t_vga_state	*st;
	uint16_t y;
	uint16_t x;

	st = vga_state();
	if (st->row < VGA_HEIGHT)
		return ;
	y = 1;
	while (y < VGA_HEIGHT)
	{
		x = 0;
		while (x < VGA_WIDTH)
		{
			st->buf[(y - 1) * VGA_WIDTH + x] = st->buf[y * VGA_WIDTH + x];
			x++;
		}
		y++;
	}
	x = 0;
	while (x < VGA_WIDTH)
	{
		st->buf[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = vga_make_entry(' ', st->color);
		x++;
	}
	st->row = VGA_HEIGHT - 1;
	if (g_scroll_delay_cycles > 0)
		scroll_pause(g_scroll_delay_cycles);
}

void	vga_set_cursor_pos(uint8_t row, uint8_t col)
{
	t_vga_state	*st;

	st = vga_state();
	if (row >= VGA_HEIGHT)
		row = VGA_HEIGHT - 1;
	if (col >= VGA_WIDTH)
		col = VGA_WIDTH - 1;
	st->row = row;
	st->col = col;
	vga_hw_update_cursor();
}