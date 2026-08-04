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

#ifndef MEMORY_H
#define MEMORY_H

#define KERNEL_VIRT_BASE 0xC0000000
#define PHYS_TO_VIRT(addr) ((uint32_t)(addr) + KERNEL_VIRT_BASE)

#define PAGE_FLAG_PRESENT   (1 << 0)
#define PAGE_FLAG_WRITE     (1 << 1)

extern uint32_t initial_page_dir[1024];

void    init_memory(uint32_t memhigh, uint32_t physical_addr_alloc_start);

void    invalidate(uint32_t vaddr);

#endif /* MEMORY_H */