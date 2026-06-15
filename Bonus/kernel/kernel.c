/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kernel.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncardozo <ncardozo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/29 00:23:35 by ncardozo          #+#    #+#             */
/*   Updated: 2026/03/30 23:56:05 by ncardozo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/bonus_includes.h"

void	kernel_main(uint32_t magic, uint32_t addr)
{
	(void)magic;
	(void)addr;
	vga_init();
	bonus_run_demo();
	while (1)
	{
		bonus_poll();
	}
}
