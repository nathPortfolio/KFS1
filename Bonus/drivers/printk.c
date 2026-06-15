/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printk.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncardozo <ncardozo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 21:02:45 by ncardozo          #+#    #+#             */
/*   Updated: 2026/03/30 23:43:04 by ncardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/bonus_includes.h"

static int	put_char_count(char c)
{
	vga_putchar(c);
	return (1);
}

static int	put_str_count(const char *str)
{
	int	count;

	if (str == NULL)
		str = "(null)";
	count = 0;
	while (*str)
	{
		vga_putchar(*str);
		str++;
		count++;
	}
	return (count);
}

static int	put_uint_base_count(uint32_t value, uint32_t base, int uppercase)
{
	const char	*digits;
	char		buf[33];
	int			idx;
	int			count;

	if (base < 2 || base > 16)
		return (0);
	digits = "0123456789abcdef";
	if (uppercase)
		digits = "0123456789ABCDEF";
	if (value == 0)
		return (put_char_count('0'));
	idx = 0;
	while (value > 0)
	{
		buf[idx++] = digits[value % base];
		value /= base;
	}
	count = 0;
	while (idx > 0)
		count += put_char_count(buf[--idx]);
	return (count);
}

static int	handle_format(char spec, va_list ap)
{
	int		count;
	int		value;
	uint32_t	uvalue;

	count = 0;
	if (spec == 'c')
		count += put_char_count((char)va_arg(ap, int));
	else if (spec == 's')
		count += put_str_count(va_arg(ap, const char *));
	else if (spec == 'd' || spec == 'i')
	{
		value = va_arg(ap, int);
		if (value < 0)
		{
			count += put_char_count('-');
			uvalue = (uint32_t)(-(long long)value);
		}
		else
			uvalue = (uint32_t)value;
		count += put_uint_base_count(uvalue, 10, 0);
	}
	else if (spec == 'u')
		count += put_uint_base_count(va_arg(ap, uint32_t), 10, 0);
	else if (spec == 'x')
		count += put_uint_base_count(va_arg(ap, uint32_t), 16, 0);
	else if (spec == 'X')
		count += put_uint_base_count(va_arg(ap, uint32_t), 16, 1);
	else if (spec == '%')
		count += put_char_count('%');
	else
	{
		count += put_char_count('%');
		count += put_char_count(spec);
	}
	return (count);
}

int	vprintk(const char *fmt, va_list ap)
{
	int	count;

	if (fmt == NULL)
		return (0);
	count = 0;
	while (*fmt)
	{
		if (*fmt == '%' && *(fmt + 1))
		{
			fmt++;
			count += handle_format(*fmt, ap);
		}
		else
			count += put_char_count(*fmt);
		fmt++;
	}
	return (count);
}

int	printk(const char *fmt, ...)
{
	va_list	ap;
	int		count;

	va_start(ap, fmt);
	count = vprintk(fmt, ap);
	va_end(ap);
	return (count);
}

int	printf(const char *fmt, ...)
{
	va_list	ap;
	int		count;

	va_start(ap, fmt);
	count = vprintk(fmt, ap);
	va_end(ap);
	return (count);
}