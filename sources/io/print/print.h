/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgama <mgama@student.42lyon.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 12:03:46 by mgama             #+#    #+#             */
/*   Updated: 2026/06/09 17:41:34 by mgama            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PRINT_H
#define PRINT_H

#include "types.h"

#define __printflike(fmtarg, firstvararg) __attribute__((__format__(__printf__, fmtarg, firstvararg)))

int printk(const char *fmt, ...) __printflike(1, 2);
int cprintk(uint8_t attrib, const char *fmt, ...) __printflike(2, 3);

void	kstackdump(void);

#endif /* PRINT_H */