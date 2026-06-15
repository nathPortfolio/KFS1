/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vga.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncardozo <ncardozo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 21:59:41 by ncardozo          #+#    #+#             */
/*   Updated: 2026/03/31 00:02:38 by ncardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/vga.h"
#include "../includes/types.h"

static uint16_t	*vga_buf;
static uint8_t	vga_col;
static uint8_t	vga_row;
static uint8_t	vga_color;

static uint16_t	vga_entry(char c, uint8_t color)
{
	return (uint16_t)c | ((uint16_t)color << 8);
}

void	vga_clear(void)
{
	int	y = 0;
	while (y < VGA_HEIGHT)
	{
		int	x = 0;
		while (x < VGA_WIDTH)
		{
			vga_buf[y * VGA_WIDTH + x] = vga_entry(' ', vga_color);
			x++;
		}
		y++;
	}
	vga_row = 0;
	vga_col = 0;
}

void	vga_set_color(vga_color_t fg, vga_color_t bg)
{
	vga_color = (uint8_t)((bg << 4) | fg);
}

void	vga_init(void)
{
	vga_buf = VGA_MEMORY;
	vga_color = (BLACK << 4) | WHITE;
	vga_row = 0;
	vga_col = 0;
	vga_clear();
}

void	vga_putchar(char c)
{
	if (c == '\n')
	{
		vga_row++;
		vga_col = 0;
		return;
	}
	
	vga_buf[vga_row * VGA_WIDTH + vga_col] = vga_entry(c, vga_color);
	vga_col++;
	if (vga_col == VGA_WIDTH)
	{
		vga_col = 0;
		vga_row++;
	}
}

void	vga_puts(const char *str)
{
	while (*str)
		vga_putchar(*str++);
}