/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vga.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncardozo <ncardozo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 23:13:40 by ncardozo          #+#    #+#             */
/*   Updated: 2026/03/29 00:21:45 by ncardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/bonus_includes.h"

static t_vga_state	g_vga;

t_vga_state	*vga_state(void)
{
	return (&g_vga);
}

static void	outb(uint16_t port, uint8_t value)
{
	__asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

uint16_t	vga_make_entry(char c, uint8_t color)
{
	return ((uint16_t)c | ((uint16_t)color << 8));
}

void	vga_hw_update_cursor(void)
{
	t_vga_state	*st;
	uint16_t pos;

	st = vga_state();
	pos = (uint16_t)(st->row * VGA_WIDTH + st->col);
	outb(0x3D4, 0x0F);
	outb(0x3D5, (uint8_t)(pos & 0xFF));
	outb(0x3D4, 0x0E);
	outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

void	vga_hw_enable_cursor(uint8_t cursor_start, uint8_t cursor_end)
{
	outb(0x3D4, 0x0A);
	outb(0x3D5, (uint8_t)((cursor_start & 0x1F)));
	outb(0x3D4, 0x0B);
	outb(0x3D5, (uint8_t)((cursor_end & 0x1F)));
}

void	vga_clear(void)
{
	t_vga_state	*st;
	uint16_t y;
	uint16_t x;

	st = vga_state();
	y = 0;
	while (y < VGA_HEIGHT)
	{
		x = 0;
		while (x < VGA_WIDTH)
		{
			st->buf[y * VGA_WIDTH + x] = vga_make_entry(' ', st->color);
			x++;
		}
		y++;
	}
	st->row = 0;
	st->col = 0;
	vga_hw_update_cursor();
}

void	vga_init(void)
{
	g_vga.buf = VGA_MEMORY;
	g_vga.color = (BLACK << 4) | WHITE;
	g_vga.row = 0;
	g_vga.col = 0;
	vga_hw_enable_cursor(13, 15);
	vga_clear();
}

void	vga_putchar(char c)
{
	t_vga_state	*st;

	st = vga_state();
	if (c == '\n')
	{
		st->row++;
		st->col = 0;
	}
	else if (c == '\r')
		st->col = 0;
	else if (c == '\b')
	{
		if (st->col > 0)
			st->col--;
		st->buf[st->row * VGA_WIDTH + st->col] = vga_make_entry(' ', st->color);
	}
	else
	{
		st->buf[st->row * VGA_WIDTH + st->col] = vga_make_entry(c, st->color);
		st->col++;
		if (st->col == VGA_WIDTH)
		{
			st->col = 0;
			st->row++;
		}
	}
	vga_scroll_if_needed();
	vga_hw_update_cursor();
}

void	vga_puts(const char *str)
{
	while (*str)
		vga_putchar(*str++);
}