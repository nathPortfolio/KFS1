#ifndef SCROLL_AND_CURSOR_H
# define SCROLL_AND_CURSOR_H

# include "types.h"

void	vga_scroll_if_needed(void);
void	vga_set_cursor_pos(uint8_t row, uint8_t col);
void	vga_set_scroll_delay(uint32_t cycles);

#endif