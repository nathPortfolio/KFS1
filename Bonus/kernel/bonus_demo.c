/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_demo.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncardozo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 23:05:00 by ncardozo          #+#    #+#             */
/*   Updated: 2026/04/20 13:32:50 by ncardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/bonus_includes.h"

static void	print_two_digits(uint8_t n)
{
	vga_putchar((char)('0' + ((n / 10) % 10)));
	vga_putchar((char)('0' + (n % 10)));
}

static void	pause_cycles(uint32_t cycles)
{
	volatile uint32_t	i;

	i = 0;
	while (i < cycles)
		i++;
}

static void	pause_before_color_demo(void)
{
	uint8_t	i;

	vga_set_color(WHITE, BLACK);
	vga_puts("\nSwitching to color demo");
	i = 0;
	while (i < 3)
	{
		pause_cycles(640000000);
		vga_puts(".");
		i++;
	}
	pause_cycles(640000000);
	vga_puts("\n");
}

static void	run_scroll_demo(void)
{
	uint8_t		i;
	vga_color_t	palette[8];

	vga_set_scroll_delay(28000000);
	palette[0] = WHITE;
	palette[1] = LIGHT_CYAN;
	palette[2] = LIGHT_GREEN;
	palette[3] = YELLOW;
	palette[4] = LIGHT_RED;
	palette[5] = LIGHT_MAGENTA;
	palette[6] = LIGHT_BLUE;
	palette[7] = LIGHT_GREY;
	vga_set_color(WHITE, BLACK);
	vga_puts("[1/2] Scroll + cursor demo\n");
	printk("This prints %u numbered lines on a %u-line screen.\n", 40, 25);
	vga_puts("Expected: early lines disappear as new lines are added.\n\n");
	i = 0;
	while (i < 40)
	{
		vga_set_color(palette[i % 8], BLACK);
		vga_puts("Line ");
		print_two_digits(i);
		vga_puts(": scroll proof line\n");
		i++;
	}
	vga_set_color(WHITE, BLACK);
	vga_puts("\nIf Line 00 is gone now, scrolling is working.\n");
	vga_set_scroll_delay(0);
}

static void	run_color_demo(void)
{
	uint8_t	i;

	vga_set_color(WHITE, BLACK);
	vga_puts("[2/2] Color demo\n");
	vga_puts("Foreground color table (00..15) on black background:\n\n");
	i = 0;
	while (i < 16)
	{
		vga_set_color((vga_color_t)i, BLACK);
		vga_puts("FG ");
		print_two_digits(i);
		vga_puts(": The quick brown fox jumps over the lazy dog.\n");
		i++;
	}
	vga_set_color(WHITE, BLACK);
	vga_puts("\nBackground color table (00..15) with white text:\n\n");
	i = 0;
	while (i < 16)
	{
		vga_set_color(WHITE, (vga_color_t)i);
		vga_puts("BG ");
		print_two_digits(i);
		vga_puts(": color preview");
		vga_set_color(WHITE, BLACK);
		vga_puts("\n");
		i++;
	}
	vga_puts("\nColor helper demo: ");
	vga_puts_color("GREEN", LIGHT_GREEN, BLACK);
	vga_puts(", ");
	vga_puts_color("RED", LIGHT_RED, BLACK);
	vga_puts(", ");
	vga_puts_color("CYAN", LIGHT_CYAN, BLACK);
	vga_puts(".\n");
	vga_set_color(WHITE, BLACK);
	vga_puts("\nIf each label has different visible colors, stage 2 works.\n");
}

static void	start_keyboard_demo(void)
{
	vga_clear();
	keyboard_init();
	screens_init();
	vga_set_cursor_pos(1, 0);
	vga_puts("Keyboard demo: type and switch with Alt+1/Alt+2/Alt+3\n");
	vga_puts("Each screen keeps its own text, cursor, and identity color.\n\n");
	screens_refresh_status_bar();
}

void	bonus_poll(void)
{
	t_key_event	event;
	uint8_t		target;

	if (!keyboard_read_event(&event))
		return ;
	if (event.alt && event.scancode >= 2 && event.scancode <= 4)
	{
		target = (uint8_t)(event.scancode - 2);
		screens_switch(target);
		printk("\nSwitched to screen %u\n", (uint32_t)(target + 1));
		screens_refresh_status_bar();
		return ;
	}
	if (event.has_char && !event.alt)
	{
		vga_putchar(event.ch);
		screens_refresh_status_bar();
	}
}

void	bonus_run_demo(void)
{
	run_scroll_demo();
	pause_before_color_demo();
	vga_clear();
	run_color_demo();
	pause_before_color_demo();
	start_keyboard_demo();
}