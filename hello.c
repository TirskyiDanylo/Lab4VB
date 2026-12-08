// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>

static unsigned int count = 1;
module_param(count, uint, 0444);
MODULE_PARM_DESC(count, "Number of times to print Hello, world! (default: 1)");

struct hello_event {
	struct list_head list;
	ktime_t timestamp;
};

static LIST_HEAD(hello_list);

static int __init hello_init(void)
{
	unsigned int i;
	struct hello_event *item, *tmp;

	if (count > 10) {
		pr_err("hello: count=%u is greater than 10, aborting\n", count);
		return -EINVAL;
	}

	if (count == 0 || (count >= 5 && count <= 10))
		pr_warn("hello: count=%u is 0 or between 5 and 10\n", count);

	for (i = 0; i < count; i++) {
		item = kmalloc(sizeof(*item), GFP_KERNEL);
		if (!item)
			goto err_alloc;

		item->timestamp = ktime_get();
		list_add_tail(&item->list, &hello_list);
		pr_info("Hello, world!\n");
	}

	return 0;

err_alloc:
	pr_err("hello: failed to allocate memory\n");
	list_for_each_entry_safe(item, tmp, &hello_list, list) {
		list_del(&item->list);
		kfree(item);
	}
	return -ENOMEM;
}

static void __exit hello_exit(void)
{
	struct hello_event *item, *tmp;

	list_for_each_entry_safe(item, tmp, &hello_list, list) {
		pr_info("hello: event timestamp = %lld ns\n",
			ktime_to_ns(item->timestamp));
		list_del(&item->list);
		kfree(item);
	}
}

module_init(hello_init);
module_exit(hello_exit);

MODULE_AUTHOR("Tirskyi Danylo");
MODULE_DESCRIPTION("Lab 4: Hello World kernel module with parameter and list");
MODULE_LICENSE("GPL");
