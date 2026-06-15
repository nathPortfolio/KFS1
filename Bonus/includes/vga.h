#ifndef VGA_H
# define VGA_H

# include "types.h"
# include "scroll_and_cursor.h"

# define VGA_WIDTH	80
# define VGA_HEIGHT	25
# define VGA_MEMORY	(uint16_t*)0xB8000

typedef struct s_vga_state	t_vga_state;

typedef enum
{
	BLACK = 0,
	BLUE,
	GREEN,
	CYAN,
	RED,
	MAGENTA,
	BROWN,
	LIGHT_GREY,
	DARK_GREY,
	LIGHT_BLUE,
	LIGHT_GREEN,
	LIGHT_CYAN,
	LIGHT_RED,
	LIGHT_MAGENTA,
	YELLOW,
	WHITE
} vga_color_t;

void		vga_init(void);
void		vga_putchar(char c);
void		vga_puts(const char *str);
void		vga_set_cursor_pos(uint8_t row, uint8_t col);
void		vga_clear(void);

/* Shared helpers used by split VGA modules */
t_vga_state	*vga_state(void);
uint16_t	vga_make_entry(char c, uint8_t color);
void		vga_hw_update_cursor(void);
void		vga_hw_enable_cursor(uint8_t cursor_start, uint8_t cursor_end);

#endif
