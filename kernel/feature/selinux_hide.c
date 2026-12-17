#include <linux/init.h>
#include <linux/printk.h>
#include <linux/types.h>
#include <linux/static_key.h>

#include "selinux_hide.h"
#include "klog.h"
#include "policy/feature.h"

DEFINE_STATIC_KEY_FALSE(ksu_selinux_hide);

static int kernel_selinux_hide_feature_get(u64 *value)
{
    *value = static_key_enabled(&ksu_selinux_hide) ? 1 : 0;
    return 0;
}

static int kernel_selinux_hide_feature_set(u64 value)
{
    bool enable = value != 0;
    if (enable) {
        static_key_enable(&ksu_selinux_hide.key);
    } else {
        static_key_disable(&ksu_selinux_hide.key);
    }
    pr_info("selinux_hide: set to %d\n", enable);
    return 0;
}

static const struct ksu_feature_handler ksu_selinux_hide_handler = {
    .feature_id = KSU_FEATURE_SELINUX_HIDE,
    .name = "selinux_hide",
    .get_handler = kernel_selinux_hide_feature_get,
    .set_handler = kernel_selinux_hide_feature_set,
};

void __init ksu_selinux_hide_init(void)
{
    if (ksu_register_feature_handler(&ksu_selinux_hide_handler)) {
        pr_err("Failed to register selinux_hide feature handler\n");
    }
}

void __exit ksu_selinux_hide_exit(void)
{
    ksu_unregister_feature_handler(KSU_FEATURE_SELINUX_HIDE);
}
