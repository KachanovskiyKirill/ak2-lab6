// SPDX-License-Identifier: GPL-2.0
/*
 * hello1.c - exports print_hello() and keeps a list of print timings.
 * Lab 6: fault injection - on the 5th call kmalloc() "returns NULL".
 */
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include "hello1.h"

MODULE_AUTHOR("Kyrylo Kachanovskyi <kachanovskiy.kirill@lll.kpi.ua>");
MODULE_DESCRIPTION("hello1: print_hello() with injected kmalloc() failure");
MODULE_LICENSE("Dual BSD/GPL");

#define FAIL_ON_CALL 5

struct hello_event {
	struct list_head list;
	ktime_t start;
	ktime_t end;
};

static LIST_HEAD(hello_events);
static uint calls;

int print_hello(void)
{
	struct hello_event *ev;

	calls++;
	/* fault injection: pretend that kmalloc() returned NULL */
	if (calls == FAIL_ON_CALL)
		ev = NULL;
	else
		ev = kmalloc(sizeof(*ev), GFP_KERNEL);

	ev->start = ktime_get();
	pr_info("Hello, world! (call %u)\n", calls);
	ev->end = ktime_get();
	list_add_tail(&ev->list, &hello_events);

	return 0;
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("loaded, kmalloc() will fail on call %d\n", FAIL_ON_CALL);
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_event *ev, *tmp;
	uint n = 0;

	list_for_each_entry_safe(ev, tmp, &hello_events, list) {
		pr_info("print %u took %lld ns\n", ++n,
			ktime_to_ns(ktime_sub(ev->end, ev->start)));
		list_del(&ev->list);
		kfree(ev);
	}
	pr_info("unloaded, %u events freed\n", n);
}

module_init(hello1_init);
module_exit(hello1_exit);
