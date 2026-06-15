#ifndef COLORS_H
# define COLORS_H

# include "types.h"
# include "vga.h"

void	    vga_set_color_code(uint8_t color);
uint8_t	    vga_get_color(void);
void	    vga_set_color(vga_color_t fg, vga_color_t bg);
void	    vga_puts_color(const char *str, vga_color_t fg, vga_color_t bg);

#endif