// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2021 Samsung Electronics Co., Ltd.
 *      http://www.samsung.com
 *
 * Samsung debugging code
 */
#include <linux/kernel.h>
#include <linux/module.h>
#include <trace/hooks/sched.h>

static bool __is_might_sleep_bug(struct task_struct *tsk)
{
	return (tsk == NULL);
}

/*
 * android_rvh_schedule_bug carried the offending task in 5.10 and carries
 * nothing in 6.1 (TP_PROTO(void *unused)). The hook only fires on an actual
 * schedule bug, so the task that hit it is current; __is_might_sleep_bug()
 * can no longer filter on a NULL task and the panic becomes unconditional
 * under CONFIG_SEC_DEBUG_ATOMIC_SLEEP_PANIC. That is a behaviour change and
 * it is deliberate: the alternative is to drop the check entirely.
 */
static void _secdbg_trace_sched_bug(void *ignore, void *unused)
{
	if (IS_ENABLED(CONFIG_SEC_DEBUG_ATOMIC_SLEEP_PANIC) &&
			!__is_might_sleep_bug(current))
		BUG();
}

int __init secdbg_atsl_init(void)
{
	pr_info("%s\n", __func__);

	register_trace_android_rvh_schedule_bug(_secdbg_trace_sched_bug, NULL);
	/*
	 * android_rvh_dequeue_task_idle does not exist in ACK 6.1; there is no
	 * hook left to attach to, so this registration is gone rather than
	 * redirected at something else.
	 */

	return 0;
}

MODULE_DESCRIPTION("Samsung Debug Atomic Sleep driver");
MODULE_LICENSE("GPL v2");
