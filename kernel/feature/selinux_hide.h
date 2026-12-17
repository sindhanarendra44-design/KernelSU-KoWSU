#ifndef __KSU_H_SELINUX_HIDE
#define __KSU_H_SELINUX_HIDE

#include <linux/types.h>
#include <linux/jump_label.h>

extern struct static_key_false ksu_selinux_hide;

void ksu_selinux_hide_init(void);
void ksu_selinux_hide_exit(void);

#endif
