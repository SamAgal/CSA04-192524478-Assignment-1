#include <linux/init.h>
#include <linux/module.h>
static int __init metro_init(void) { pr_info("metro: module loaded\n"); return 0; }
static void __exit metro_exit(void) { pr_info("metro: module removed\n"); }
module_init(metro_init);
module_exit(metro_exit);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Metro demo module");
