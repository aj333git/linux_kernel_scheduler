// scheduler_demo.c
//
// Linux Kernel Scheduler Demo
// Compatible with Ubuntu 22.04 (Kernel 5.15.x)

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/sched/signal.h>
#include <linux/sched.h>
#include <linux/seq_file.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Amit Joshi");
MODULE_DESCRIPTION("Linux Scheduler Demo (Kernel 5.15)");
MODULE_VERSION("1.0");

#define PROC_NAME "scheduler_demo"

static int scheduler_show(struct seq_file *m, void *v)
{
    struct task_struct *task;

    int total = 0;
    int running = 0;
    int sleeping = 0;
    int stopped = 0;
    int zombie = 0;

    seq_printf(m,
        "=============================================================\n");
    seq_printf(m,
        "          Linux Scheduler Demonstration (5.15)\n");
    seq_printf(m,
        "=============================================================\n\n");

    seq_printf(m,
        "Current Process\n");
    seq_printf(m,
        "-------------------------------------------------------------\n");

    seq_printf(m,
        "PID           : %d\n", current->pid);

    seq_printf(m,
        "Name          : %s\n", current->comm);

    seq_printf(m,
        "CPU           : %d\n", task_cpu(current));

    seq_printf(m,
        "Priority      : %d\n", current->prio);

    seq_printf(m,
        "Static Prio   : %d\n", current->static_prio);

    seq_printf(m,
        "Normal Prio   : %d\n", current->normal_prio);

    seq_printf(m,
        "Nice          : %d\n",
        task_nice(current));

    seq_printf(m,
        "State         : %u\n",
        READ_ONCE(current->__state));

    seq_printf(m,
        "\n");

    seq_printf(m,
        "=============================================================\n");

    seq_printf(m,
        " PID     CPU  PRIO  NICE   STATE     COMMAND\n");

    seq_printf(m,
        "-------------------------------------------------------------\n");

    for_each_process(task) {

        unsigned int state;

        total++;

        state = READ_ONCE(task->__state);

        if (task_is_running(task))
            running++;

        if (state == TASK_INTERRUPTIBLE ||
            state == TASK_UNINTERRUPTIBLE)
            sleeping++;

        if (state == __TASK_STOPPED)
            stopped++;

        if (state == EXIT_ZOMBIE)
            zombie++;

        seq_printf(m,
            "%5d %5d %5d %5d %8u   %s\n",
            task->pid,
            task_cpu(task),
            task->prio,
            task_nice(task),
            state,
            task->comm);
    }

    seq_printf(m,
        "\n=============================================================\n");

    seq_printf(m,
        "Scheduler Statistics\n");

    seq_printf(m,
        "-------------------------------------------------------------\n");

    seq_printf(m,
        "Total Processes : %d\n", total);

    seq_printf(m,
        "Running         : %d\n", running);

    seq_printf(m,
        "Sleeping        : %d\n", sleeping);

    seq_printf(m,
        "Stopped         : %d\n", stopped);

    seq_printf(m,
        "Zombie          : %d\n", zombie);

    seq_printf(m,
        "=============================================================\n");

    return 0;
}

static int scheduler_open(struct inode *inode,
                          struct file *file)
{
    return single_open(file,
                       scheduler_show,
                       NULL);
}

static const struct proc_ops scheduler_proc_ops = {

    .proc_open    = scheduler_open,
    .proc_read    = seq_read,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
};

static int __init scheduler_demo_init(void)
{
    proc_create(PROC_NAME,
                0444,
                NULL,
                &scheduler_proc_ops);

    pr_info("Scheduler Demo Loaded\n");
    pr_info("Read /proc/%s\n", PROC_NAME);

    return 0;
}

static void __exit scheduler_demo_exit(void)
{
    remove_proc_entry(PROC_NAME, NULL);

    pr_info("Scheduler Demo Unloaded\n");
}

module_init(scheduler_demo_init);
module_exit(scheduler_demo_exit);
