#ifndef VGA_H
# define VGA_H

# define VGA_WIDTH	80
# define VGA_HEIGHT	25
# define VGA_MEMORY	(uint16_t*)0xB8000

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

void	vga_init(void);
void	vga_putchar(char c);
void	vga_puts(const char *str);
void	vga_set_color(vga_color_t fg, vga_color_t bg);
void	vga_clear(void);

#endif