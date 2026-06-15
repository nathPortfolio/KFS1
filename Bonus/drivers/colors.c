/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   colors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncardozo <ncardozo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/29 00:10:00 by ncardozo          #+#    #+#             */
/*   Updated: 2026/03/30 23:42:50 by ncardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/bonus_includes.h"

void	vga_set_color_code(uint8_t color)
{
	vga_state()->color = color;
}

uint8_t	vga_get_color(void)
{
	return (vga_state()->color);
}

void	vga_set_color(vga_color_t fg, vga_color_t bg)
{
	vga_set_color_code((uint8_t)((bg << 4) | fg));
}

void	vga_puts_color(const char *str, vga_color_t fg, vga_color_t bg)
{
	uint8_t saved;

    saved = vga_get_color();
	vga_set_color(fg, bg);
	vga_puts(str);
	vga_set_color_code(saved);
}