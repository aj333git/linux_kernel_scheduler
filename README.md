# Linux Kernel Scheduler Demonstration (Ubuntu 22.04 | Linux 5.15)

---

# Linux Kernel Scheduler Demo

A Linux Kernel Module (LKM) that demonstrates how the Linux scheduler represents processes inside the kernel by exposing scheduler information through the **/proc** filesystem.

This project is intended as a **learning-oriented kernel module**, showing modern Linux Kernel programming practices for Ubuntu **22.04 (Kernel 5.15.x)**.

It demonstrates:

- Linux Scheduler basics
- Process iteration
- Current process information
- Process priorities
- Nice values
- CPU assignment
- Process states
- proc filesystem
- seq_file interface
- Safe concurrent kernel reads

---

# Features

✔ Modern Linux Kernel APIs

✔ Linux Kernel 5.15 compatible

✔ No deprecated scheduler APIs

✔ Uses seq_file interface

✔ Uses proc filesystem

✔ Safe concurrent access using READ_ONCE()

✔ Demonstrates scheduler-related kernel APIs

---

# Learning Objectives

After completing this project you should understand

- Linux scheduler overview
- What is task_struct
- Current executing process
- Scheduler priorities
- Nice values
- Process states
- Kernel linked list traversal
- proc filesystem
- seq_file
- Kernel module lifecycle

---

# Project Structure

```
scheduler_demo/
│
├── Makefile
├── scheduler_demo.c
└── README.md
```

---

# Scheduler Architecture

```
                 User Space
                      │
                      │
        cat /proc/scheduler_demo
                      │
                      ▼
      Virtual File System (VFS)
                      │
                      ▼
            proc filesystem
                      │
                      ▼
          scheduler_open()
                      │
                      ▼
         single_open(seq_file)
                      │
                      ▼
         scheduler_show()
                      │
                      ▼
        Iterate task_struct list
                      │
                      ▼
          seq_printf() output
                      │
                      ▼
             Terminal Output
```

---

# Linux Scheduler Overview

Every process running inside Linux is represented by

```
task_struct
```

This structure contains

- PID
- Process Name
- Scheduler information
- Priority
- Nice value
- CPU information
- Memory management
- Credentials
- File descriptors
- Process state
- Scheduling class

A simplified view is

```
task_struct

+--------------------+
| PID                |
+--------------------+
| Process Name       |
+--------------------+
| Priority           |
+--------------------+
| Nice Value         |
+--------------------+
| State              |
+--------------------+
| CPU                |
+--------------------+
| Parent             |
+--------------------+
| Children           |
+--------------------+
| Memory             |
+--------------------+
```

---

# Module Execution Flow

```
Load Module

        │

        ▼

Creates

/proc/scheduler_demo

        │

        ▼

User executes

cat /proc/scheduler_demo

        │

        ▼

scheduler_open()

        │

        ▼

scheduler_show()

        │

        ▼

Current Process Information

        │

        ▼

for_each_process()

        │

        ▼

Scheduler Statistics

        │

        ▼

seq_printf()

        │

        ▼

User receives formatted output
```

---

# Compilation

```
make
```

---

# Module Signing (Secure Boot)

```
sudo /usr/src/linux-headers-$(uname -r)/scripts/sign-file \
sha256 \
~/kernel_keys/MOK.key \
~/kernel_keys/MOK.crt \
scheduler_demo.ko
```

---

# Load Module

```
sudo insmod scheduler_demo.ko
```

---

# Verify Kernel Messages

```
dmesg | tail
```

Example

```
Scheduler Demo Loaded
Read /proc/scheduler_demo
```

---

# Read Scheduler Information

```
cat /proc/scheduler_demo
```

Example Output

```
=========================================================
Linux Scheduler Demonstration (5.15)
=========================================================

Current Process

PID          : 2846
Name         : cat
CPU          : 3
Priority     : 120
Static Prio  : 120
Normal Prio  : 120
Nice         : 0
State        : 0

=========================================================

PID    CPU  PRIO NICE STATE COMMAND

1      0    120    0      0 systemd
2      0    120    0      1 kthreadd
...
```

---

# Remove Module

```
sudo rmmod scheduler_demo
```

---

# Kernel Messages

```
dmesg | tail
```

Example

```
Scheduler Demo Unloaded
```

---

# Internal Execution Flow

```
User

↓

cat /proc/scheduler_demo

↓

VFS

↓

proc filesystem

↓

scheduler_open()

↓

single_open()

↓

scheduler_show()

↓

Current Process

↓

for_each_process()

↓

seq_printf()

↓

Terminal
```

---

# Source Code Walkthrough

---

## Module Metadata

```
MODULE_LICENSE()
MODULE_AUTHOR()
MODULE_DESCRIPTION()
MODULE_VERSION()
```

These macros register metadata about the module.

---

## proc Entry

```
proc_create()
```

Creates

```
/proc/scheduler_demo
```

which becomes visible to userspace.

---

## Opening the proc File

```
scheduler_open()
```

calls

```
single_open()
```

which connects

```
scheduler_show()
```

to the proc file.

---

## Display Function

```
scheduler_show()
```

This function is responsible for generating the contents of

```
/proc/scheduler_demo
```

Every time

```
cat /proc/scheduler_demo
```

is executed

the kernel invokes

```
scheduler_show()
```

---

# Current Process

```
current
```

points to the process currently executing on the CPU.

```
Current CPU

      CPU0

        │

        ▼

+------------------+

current

+------------------+

PID

Name

Priority

State

...

+------------------+
```

---

# Iterating Through Processes

```
for_each_process(task)
```

walks through every process in the system.

Conceptually

```
task1

↓

task2

↓

task3

↓

task4

↓

...

↓

taskN
```

The macro internally traverses the kernel process list.

---

# CPU Information

```
task_cpu(task)
```

Returns the CPU currently associated with the task.

Example

```
CPU0

systemd

bash

CPU1

chrome

CPU2

gcc

CPU3

cat
```

---

# Process Priority

```
task->prio
```

Returns scheduler priority.

Lower value

↓

Higher scheduling priority.

Higher value

↓

Lower scheduling priority.

---

# Static Priority

```
task->static_prio
```

Base priority assigned to the task.

Normally derived from

```
nice value
```

---

# Normal Priority

```
task->normal_prio
```

Priority used for normal scheduling.

---

# Nice Value

```
task_nice(task)
```

Returns

```
-20

↓

Highest Priority

↓

0

↓

Default

↓

+19

↓

Lowest Priority
```

---

# Process State

Safely read using

```
READ_ONCE(task->__state)
```

Why?

Because scheduler state may change concurrently while reading.

READ_ONCE prevents compiler optimizations that could produce inconsistent reads.

---

# Running Process Detection

```
task_is_running(task)
```

Checks whether a task is runnable or currently executing.

---

# Scheduler Statistics

The module counts

```
Running

Sleeping

Stopped

Zombie

Total Processes
```

Example

```
Process List

│

├── Running

├── Sleeping

├── Zombie

├── Stopped

└── Total
```

---

# Why READ_ONCE()

Without

```
READ_ONCE()
```

compiler optimizations may read changing variables multiple times.

Using

```
READ_ONCE(variable)
```

guarantees one atomic compiler-visible read.

---

# Why seq_file?

Large kernel outputs cannot safely use repeated printk().

Instead,

```
seq_file
```

provides

- buffering
- pagination
- safe iteration
- large output support

---

# seq_file Workflow

```
User

↓

cat

↓

proc file

↓

single_open()

↓

scheduler_show()

↓

seq_printf()

↓

seq_read()

↓

Terminal
```

---

# proc Filesystem

Purpose

Expose runtime kernel information.

Examples

```
/proc/cpuinfo

/proc/meminfo

/proc/modules

/proc/uptime

/proc/version

/proc/scheduler_demo
```

---

# proc vs sysfs vs debugfs

| Filesystem | Purpose | Typical Usage |
|------------|----------|---------------|
| `/proc` | Runtime kernel and process information | Diagnostics |
| `/sys` | Kernel object configuration | Drivers, devices |
| `/sys/kernel/debug` | Developer debugging | Internal driver state |

---

# Module Lifecycle

```
insmod

↓

module_init()

↓

proc_create()

↓

Module Active

↓

cat /proc/scheduler_demo

↓

scheduler_show()

↓

rmmod

↓

module_exit()

↓

remove_proc_entry()
```

---

# Important Kernel APIs Used

| API | Purpose |
|------|----------|
| current | Current executing task |
| task_struct | Process descriptor |
| for_each_process() | Iterate over all processes |
| task_cpu() | CPU associated with task |
| task_nice() | Nice value |
| task_is_running() | Check runnable state |
| READ_ONCE() | Safe concurrent read |
| proc_create() | Create proc entry |
| remove_proc_entry() | Remove proc entry |
| seq_printf() | Print into seq_file |
| single_open() | Connect proc file with display function |
| seq_read() | Read proc output |
| seq_lseek() | File seek support |
| single_release() | Cleanup proc file |
| module_init() | Module load function |
| module_exit() | Module unload function |

---

# Concepts Covered

- Linux Kernel Modules
- Linux Scheduler
- task_struct
- Process Management
- Process States
- Scheduler Priorities
- Nice Values
- Current Process
- CPU Assignment
- proc Filesystem
- seq_file
- Virtual File System (VFS)
- Kernel Iterators
- Safe Concurrent Reads
- Linux Module Lifecycle
- Kernel/User Space Interaction

---

# Expected Learning Outcome

After studying this project, you should be able to

- Write Linux kernel modules using modern APIs.
- Create custom entries inside the `/proc` filesystem.
- Traverse every process in the Linux kernel.
- Understand how Linux stores process information in `task_struct`.
- Read scheduler metadata such as PID, CPU, priority, nice value, and process state.
- Safely access kernel data using `READ_ONCE()`.
- Use the `seq_file` interface to generate efficient `/proc` output.
- Understand the complete path from a userspace command (`cat /proc/...`) to kernel execution.
- Differentiate the purposes of `/proc`, `/sys`, and `debugfs`.
- Build a strong foundation for advanced scheduler topics such as scheduling classes, CFS (Completely Fair Scheduler), kernel threads, CPU affinity, load balancing, and scheduler internals.
```
