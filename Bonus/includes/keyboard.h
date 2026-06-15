#ifndef KEYBOARD_H
# define KEYBOARD_H

# include "types.h"

typedef struct s_key_event
{
	uint8_t	scancode;
	uint8_t	alt;
	char	ch;
	uint8_t	has_char;
} t_key_event;

void	keyboard_init(void);
int		keyboard_read_event(t_key_event *event);
int		keyboard_read_char(char *out_char);

#endif
