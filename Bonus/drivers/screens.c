/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   screens.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncardozo <ncardozo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 23:03:08 by ncardozo          #+#    #+#             */
/*   Updated: 2026/03/30 23:42:57 by ncardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/bonus_includes.h"

typedef struct s_screen_state
{
	uint16_t	cells[VGA_WIDTH * VGA_HEIGHT];
	uint8_t		row;
	uint8_t		col;
	uint8_t		color;
} t_screen_state;

static t_screen_state	g_screens[BONUS_SCREEN_COUNT];
static uint8_t			g_current_screen;

static const uint8_t	g_screen_fg[BONUS_SCREEN_COUNT] = {
	LIGHT_BLUE,
	LIGHT_GREEN,
	LIGHT_MAGENTA
};

static uint8_t	status_color(void)
{
	return ((DARK_GREY << 4) | g_screen_fg[g_current_screen]);
}

static void	draw_status_bar(void)
{
	const char	*prefix;
	uint16_t	x;
	uint16_t	idx;
	uint8_t		color;
	uint8_t		number;

	prefix = " Screen ";
	color = status_color();
	x = 0;
	while (x < VGA_WIDTH)
	{
		(VGA_MEMORY)[x] = vga_make_entry(' ', color);
		x++;
	}
	x = 0;
	while (prefix[x] && x < VGA_WIDTH)
	{
		(VGA_MEMORY)[x] = vga_make_entry(prefix[x], color);
		x++;
	}
	number = (uint8_t)('1' + g_current_screen);
	if (x < VGA_WIDTH)
		(VGA_MEMORY)[x++] = vga_make_entry((char)number, color);
	if (x < VGA_WIDTH)
		(VGA_MEMORY)[x++] = vga_make_entry('/', color);
	if (x < VGA_WIDTH)
		(VGA_MEMORY)[x++] = vga_make_entry((char)('0' + BONUS_SCREEN_COUNT), color);
	prefix = "  ALT+1/2/3 to switch";
	idx = 0;
	while (prefix[idx] && x < VGA_WIDTH)
	{
		(VGA_MEMORY)[x] = vga_make_entry(prefix[idx], color);
		x++;
		idx++;
	}
}

static void	copy_cells(uint16_t *dst, const uint16_t *src)
{
	uint16_t	i;

	i = 0;
	while (i < (VGA_WIDTH * VGA_HEIGHT))
	{
		dst[i] = src[i];
		i++;
	}
}

void	screens_init(void)
{
	t_vga_state	*st;
	uint8_t		i;

	st = vga_state();
	i = 0;
	while (i < BONUS_SCREEN_COUNT)
	{
		copy_cells(g_screens[i].cells, VGA_MEMORY);
		g_screens[i].row = st->row;
		g_screens[i].col = st->col;
		g_screens[i].color = (BLACK << 4) | g_screen_fg[i];
		i++;
	}
	g_current_screen = 0;
	st->color = (BLACK << 4) | g_screen_fg[0];
	if (st->row == 0)
		st->row = 1;
	draw_status_bar();
	vga_hw_update_cursor();
}

void	screens_switch(uint8_t index)
{
	t_vga_state	*st;

	if (index >= BONUS_SCREEN_COUNT || index == g_current_screen)
		return ;
	st = vga_state();
	copy_cells(g_screens[g_current_screen].cells, VGA_MEMORY);
	g_screens[g_current_screen].row = st->row;
	g_screens[g_current_screen].col = st->col;
	g_screens[g_current_screen].color = st->color;
	copy_cells(VGA_MEMORY, g_screens[index].cells);
	st->row = g_screens[index].row;
	st->col = g_screens[index].col;
	st->color = (BLACK << 4) | g_screen_fg[index];
	if (st->row == 0)
		st->row = 1;
	g_current_screen = index;
	draw_status_bar();
	vga_hw_update_cursor();
}

uint8_t	screens_current(void)
{
	return (g_current_screen);
}

void	screens_refresh_status_bar(void)
{
	draw_status_bar();
}