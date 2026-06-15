#ifndef PRINTK_H
# define PRINTK_H

# include "types.h"
# include <stdarg.h>

int	vprintk(const char *fmt, va_list ap);
int	printk(const char *fmt, ...);
int	printf(const char *fmt, ...);

#endif
