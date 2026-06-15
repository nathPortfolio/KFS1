/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kernel.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncardozo <ncardozo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 00:09:31 by ncardozo          #+#    #+#             */
/*   Updated: 2026/03/31 00:09:48 by ncardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/vga.h"
#include "../includes/types.h"

void    kernel_main(uint32_t magic, uint32_t addr)
{
    (void)magic;
	(void)addr;

	vga_init();
	vga_puts("42\n");

	while (1) {}
}