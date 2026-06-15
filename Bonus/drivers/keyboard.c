/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keyboard.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncardozo <ncardozo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 20:32:07 by ncardozo          #+#    #+#             */
/*   Updated: 2026/03/30 23:55:58 by ncardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/bonus_includes.h"

static uint8_t	g_shift;
static uint8_t	g_alt;

static uint8_t	inb(uint16_t port)
{
	uint8_t	value;

	__asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
	return (value);
}

static char	base_map(uint8_t sc)
{
	static const char	map[128] = {
		[2] = '1', [3] = '2', [4] = '3', [5] = '4', [6] = '5', [7] = '6',
		[8] = '7', [9] = '8', [10] = '9', [11] = '0', [12] = '-', [13] = '=',
		[14] = '\b', [15] = '\t', [16] = 'q', [17] = 'w', [18] = 'e',
		[19] = 'r', [20] = 't', [21] = 'y', [22] = 'u', [23] = 'i', [24] = 'o',
		[25] = 'p', [26] = '[', [27] = ']', [28] = '\n', [30] = 'a', [31] = 's',
		[32] = 'd', [33] = 'f', [34] = 'g', [35] = 'h', [36] = 'j', [37] = 'k',
		[38] = 'l', [39] = ';', [40] = '\'', [41] = '`', [43] = '\\', [44] = 'z',
		[45] = 'x', [46] = 'c', [47] = 'v', [48] = 'b', [49] = 'n', [50] = 'm',
		[51] = ',', [52] = '.', [53] = '/', [57] = ' '
	};

	return (map[sc]);
}

static char	shift_map(uint8_t sc)
{
	static const char	map[128] = {
		[2] = '!', [3] = '@', [4] = '#', [5] = '$', [6] = '%', [7] = '^',
		[8] = '&', [9] = '*', [10] = '(', [11] = ')', [12] = '_', [13] = '+',
		[14] = '\b', [15] = '\t', [16] = 'Q', [17] = 'W', [18] = 'E',
		[19] = 'R', [20] = 'T', [21] = 'Y', [22] = 'U', [23] = 'I', [24] = 'O',
		[25] = 'P', [26] = '{', [27] = '}', [28] = '\n', [30] = 'A', [31] = 'S',
		[32] = 'D', [33] = 'F', [34] = 'G', [35] = 'H', [36] = 'J', [37] = 'K',
		[38] = 'L', [39] = ':', [40] = '"', [41] = '~', [43] = '|', [44] = 'Z',
		[45] = 'X', [46] = 'C', [47] = 'V', [48] = 'B', [49] = 'N', [50] = 'M',
		[51] = '<', [52] = '>', [53] = '?', [57] = ' '
	};

	return (map[sc]);
}

void	keyboard_init(void)
{
	g_shift = 0;
	g_alt = 0;
}

int	keyboard_read_event(t_key_event *event)
{
	uint8_t	sc;

	if (event == NULL)
		return (FALSE);
	event->scancode = 0;
	event->alt = g_alt;
	event->ch = 0;
	event->has_char = FALSE;
	if ((inb(0x64) & 0x01) == 0)
		return (FALSE);
	sc = inb(0x60);
	if (sc == 0x2A || sc == 0x36)
	{
		g_shift = 1;
		return (FALSE);
	}
	if (sc == 0xAA || sc == 0xB6)
	{
		g_shift = 0;
		return (FALSE);
	}
	if (sc == 0x38)
	{
		g_alt = 1;
		return (FALSE);
	}
	if (sc == 0xB8)
	{
		g_alt = 0;
		return (FALSE);
	}
	if (sc & 0x80)
		return (FALSE);
	if (sc >= 128)
		return (FALSE);
	event->scancode = sc;
	event->alt = g_alt;
	if (g_shift)
		event->ch = shift_map(sc);
	else
		event->ch = base_map(sc);
	if (event->ch != 0)
		event->has_char = TRUE;
	return (TRUE);
}

int	keyboard_read_char(char *out_char)
{
	t_key_event	event;

	if (out_char == NULL)
		return (FALSE);
	if (!keyboard_read_event(&event))
		return (FALSE);
	if (event.alt)
		return (FALSE);
	if (!event.has_char)
		return (FALSE);
	*out_char = event.ch;
	return (TRUE);
}