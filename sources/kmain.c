/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kmain.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgama <mgama@student.42lyon.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 10:42:57 by mgama             #+#    #+#             */
/*   Updated: 2026/06/09 17:31:43 by mgama            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "multiboot.h"
#include "io/screen/screen.h"
#include "timer/delay.h"
#include "io/print/print.h"
#include "booting/booting.h"
#include "memory/memory.h"

#define AUTHOR "mgama"

void
print_logo()
{
	printk("\n\n\n\n\n\n\n\n");

	const char* logo =
	"                           ____       _ _ _             \n"
	"                          / ___|__ __| (_) | ___  ___   \n"
	"                         | |  _/  _` | | | |/ _ \\/ _ \\  \n"
	"                         | |_| | (_| | | | |  __/ (_) | \n"
	"                          \\____|\\__,_|_|_|_|\\___|\\___/  \n"
	"                                                       \n"
	"                            Kernel Project by " AUTHOR "\n";

	cprintk(VGA_FORE_CYAN | VGA_BACK_BLACK, "%s", logo);
}

void
ksetup(void)
{
	vga_init();

	__asm__ volatile ("sti");

	kmsleep(1500);

	disable_cursor();
	vga_clear_screen();
	print_logo();

	kmsleep(2500);
	vga_clear_screen();
	enable_cursor(14, 15);
}

int
kmain(uint32_t magic, struct multiboot_info* bootinfo)
{
	uint32_t mod1 = *(uint32_t*)(bootinfo->mods_addr + 4);
	uint32_t physical_addr_alloc_start = (mod1 + 0xFFF) & ~0xFFF;

	init_memory(bootinfo->mem_upper * 1024, physical_addr_alloc_start);

	ksetup();

	printk("Welcome to KFS%d!\n", 3);

	while (1)
		;

	return (0);
}
