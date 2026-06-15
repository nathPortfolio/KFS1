#ifndef VGA_INTERNAL_H
# define VGA_INTERNAL_H

# include "types.h"

typedef struct s_vga_state
{
	uint16_t	*buf;
	uint8_t		col;
	uint8_t		row;
	uint8_t		color;
} t_vga_state;

#endif
