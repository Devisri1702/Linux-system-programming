# Week 5: Linux kernel modules

## hello (TASK-09)
Prints a message on load and unload with printk.
Commands: make, sudo insmod hello.ko, dmesg | tail, sudo rmmod hello
Output: (paste your dmesg lines here)

## rtos (TASK-10)
Creates /proc/rtos_stats. It shows two module parameters (tasks, ticks_hz).
They can be set at insmod and changed by writing name=value.
Commands: sudo insmod rtos.ko tasks=6, cat /proc/rtos_stats,
echo "ticks_hz=500" | sudo tee /proc/rtos_stats, sudo rmmod rtos
Output: (paste your terminal output here)
