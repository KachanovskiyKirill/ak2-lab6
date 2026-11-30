// SPDX-License-Identifier: GPL-2.0
/*
 * hello2.c - calls print_hello() from hello1 print_count times.
 * Lab 6: invalid print_count triggers BUG_ON() instead of -EINVAL.
 */
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/printk.h>
#include <linux/bug.h>
#include "hello1.h"

MODULE_AUTHOR("Kyrylo Kachanovskyi <kachanovskiy.kirill@lll.kpi.ua>");
MODULE_DESCRIPTION("hello2: calls print_hello() N times, BUG_ON if N > 10");
MODULE_LICENSE("Dual BSD/GPL");

static uint print_count = 1;
module_param(print_count, uint, 0444);
MODULE_PARM_DESC(print_count,
		 "How many times to call print_hello() (default 1, max 10)");

static int __init hello2_init(void)
{
	uint i;
	int ret;

	BUG_ON(print_count > 10);

	if (print_count == 0 || (print_count >= 5 && print_count <= 10))
		pr_warn("unusual print_count=%u, continuing\n", print_count);

	for (i = 0; i < print_count; i++) {
		ret = print_hello();
		if (ret)
			return ret;
	}

	pr_info("loaded, print_hello() called %u times\n", print_count);
	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
