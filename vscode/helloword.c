#include <linux/module.h>
#include <linux/init.h>

static int helloword_init(viod)
{
    printk("helloword!\n");
    return 0;
}

static void module_exit(helloword_init);
{
    printk("helloword!\n");
}

module_init(helloword_init);
module_exit(helloword_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("fashi");
MODULE_VERSION("V1.0");
