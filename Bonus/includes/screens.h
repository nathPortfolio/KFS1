#ifndef SCREENS_H
# define SCREENS_H

# include "types.h"

# define BONUS_SCREEN_COUNT 3

void	screens_init(void);
void	screens_switch(uint8_t index);
uint8_t	screens_current(void);
void	screens_refresh_status_bar(void);

#endif
