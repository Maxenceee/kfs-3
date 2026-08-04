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

#include "types.h"
#include "memory/memory.h"
#include "std/std.h"
#include "multiboot.h"

static uint32_t page_frame_min;
static uint32_t page_frame_max;
static uint32_t total_alloc;

#define NUM_PAGES_DIRS 256
#define NUM_PAGES_FRAMES (0x100000000 / 0x1000 / 8)

uint8_t physical_memory_bitmap[NUM_PAGES_FRAMES / 8]; // Dynamically, bit array

static uint32_t page_dirs[NUM_PAGES_DIRS][1024] __attribute__((aligned(4096)));
static uint8_t page_dir_used[NUM_PAGES_DIRS];

#define CEIL(a, b) (((a + b) - 1) / b)

void
pmm_init(uint32_t memlow, uint32_t memhigh)
{
    page_frame_min = CEIL(memlow, 0x1000);
    page_frame_max = memhigh / 0x1000;
    total_alloc = 0;

    kmemset(physical_memory_bitmap, 0, sizeof(physical_memory_bitmap));
}

void
init_memory(uint32_t memhigh, uint32_t physical_addr_alloc_start)
{
    initial_page_dir[1023] = ((uint32_t)initial_page_dir - KERNEL_VIRT_BASE) | PAGE_FLAG_PRESENT | PAGE_FLAG_WRITE;
    invalidate(0xFFFFF000);

    initial_page_dir[0] = 0;
    invalidate(0);

    pmm_init(physical_addr_alloc_start, memhigh);
    kmemset(page_dirs, 0, 0x1000 * NUM_PAGES_DIRS);
    kmemset(page_dir_used, 0, NUM_PAGES_DIRS);
}

void
invalidate(uint32_t vaddr)
{
    __asm__ volatile ("invlpg (%0)" :: "r"(vaddr) : "memory");
}
