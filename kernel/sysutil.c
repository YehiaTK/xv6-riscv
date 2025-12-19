#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#define NAME_MAX 16
#define VIRT_TEST_MMIO 0x100000
#define CLINT 0x2000000L
#define MTIME (CLINT + 0xBFF8)

// --- Custom Variables ---
extern int kbd_int_cnt;
extern int c_syscall;
extern uint64 sys_getpid(void);
extern uint64 sys_getpstate(void);
extern uint64 sys_getpsize(void);

// Global variable to hold the current PRNG seed, initialized to 0.
static uint rand_seed = 0;

// MTIME register address (memory-mapped timer)
// Helper function to read mtime register
static inline uint64
read_mtime(void)
{
    return *(volatile uint64*)MTIME;
}

// Helper function to convert UNIX timestamp to datetime
static void
timestamp_to_datetime(uint64 timestamp, struct datetime *dt)
{


    // Days per month (non-leap year)
    const int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // Calculate time components
    dt->second = timestamp % 60;
    timestamp /= 60;
    dt->minute = timestamp % 60;
    timestamp /= 60;
    dt->hour = timestamp % 24;
    timestamp /= 24;

    // timestamp is now in days since epoch (Jan 1, 1970)
    uint64 days = timestamp;

    // Calculate year
    int year = 1970;
    while (1) {
        int is_leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        int days_in_year = is_leap ? 366 : 365;

        if (days >= days_in_year) {
            days -= days_in_year;
            year++;
        } else {
            break;
        }
    }
    dt->year = year;

    // Calculate month and day
    int is_leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    int month = 0;

    for (month = 0; month < 12; month++) {
        int days_this_month = days_in_month[month];
        if (month == 1 && is_leap) {  // February in leap year
            days_this_month = 29;
        }

        if (days >= days_this_month) {
            days -= days_this_month;
        } else {
            break;
        }
    }

    dt->month = month + 1;  // months are 1-indexed
    dt->day = days + 1;     // days are 1-indexed
}

// System call implementation for datetime
uint64
sys_datetime(void)
{
    uint64 user_dt_addr;
    struct datetime dt;

    // Get the user-space address of the datetime structure
    argaddr(0, &user_dt_addr);

    // Read the current mtime value
    uint64 current_mtime = read_mtime();

    // Convert mtime ticks to seconds
    // QEMU's mtime increments at 10 MHz (10,000,000 ticks per second)
    uint64 ticks_per_second = 10000000;
    uint64 elapsed_seconds = current_mtime / ticks_per_second;

    // Calculate current timestamp
    uint64 current_timestamp = BOOT_EPOCH + elapsed_seconds + 7200;

    // Convert timestamp to datetime structure
    timestamp_to_datetime(current_timestamp, &dt);

    // Copy the datetime structure to user space
    struct proc *p = myproc();
    if (copyout(p->pagetable, user_dt_addr, (char*)&dt, sizeof(dt)) < 0) {
        return (uint64)-1;  // copyout failed
    }

    return 0;  // Success
}



uint64 sys_kbdint(void)
{
    return kbd_int_cnt;
}

uint64 sys_countsyscall(void)
{
    return c_syscall;
}


uint64
sys_getppid(void)
{
    struct proc *p = myproc();

    if (p->parent == 0) {
        return 0;
    }

    return p->parent->pid;
}

uint64
sys_rando(void)
{
    if (rand_seed == 0) {
        rand_seed = (uint)r_time();
        if (rand_seed == 0) {
            rand_seed = 1;
        }
    }

    rand_seed = rand_seed * 1103515245 + 12345;

    return (uint64)rand_seed;
}

// Function to handle the actual shutdown logic
void
qemu_exit_shutdown()
{
  printf("System is shutting down...\n");
  *(volatile uint32*)VIRT_TEST_MMIO = 0x5555;
  for(;;)
   ;
}

// System call implementation for shutdown
uint64
sys_shutdown(void)
{
  qemu_exit_shutdown();
  return 0; // Should never be reached
}

// =========================================================================
// NEW/MODIFIED SYSTEM CALLS FOR PROCESS NAME AND PRINTING
// =========================================================================

// sys_getpname will now take a user-space buffer address and max length.
// It uses argaddr() and argint() to securely read these arguments.
// It returns the number of bytes copied to the user buffer.
// The functions argint and argaddr are defined in syscall.c, so we remove
// their re-definitions here to resolve the compilation errors.
uint64
sys_getpname(void)
{
  uint64 buf_addr; // address of user buffer
  int maxlen;      // max length of user buffer
  struct proc *p = myproc();
  int len;
  int i;

  // 1. Get arguments from user space
  argaddr(0, &buf_addr);
  argint(1, &maxlen);

  // Check for invalid maxlen
  if (maxlen <= 0) {
    return (uint64)-1;
  }

  // 2. Calculate the length of the process name manually
  len = 0;
  for (i = 0; i < NAME_MAX && p->name[i] != '\0'; i++) {
    len++;
  }
  len++; // Include space for null terminator

  // 3. Determine how much to copy
  if (len > maxlen) {
    len = maxlen;
  }

  // 4. Copy the process name to user space
  // Copy len-1 characters, leaving room for null terminator
  if (len > 1) {
    if (copyout(p->pagetable, buf_addr, p->name, len - 1) < 0) {
      return (uint64)-1; // copyout failed
    }
  }

  // 5. Add null terminator
  char null_term = '\0';
  if (copyout(p->pagetable, buf_addr + len - 1, &null_term, 1) < 0) {
    return (uint64)-1; // copyout failed
  }

  // Return the number of bytes copied (including null terminator)
  return (uint64)len;
}

// sys_getptable now calls the other system calls correctly.
uint64
sys_getptable(void)
{
    // WARNING: This print statement is running in KERNEL SPACE.
    // It will only print to the kernel console (e.g., QEMU).

    // Since sys_getpname now takes arguments, we cannot call it without them.
    // To print the name in the kernel, we access the proc structure directly:
    struct proc *p = myproc();

    printf("%d %d %d %d %s\n",
           (int)sys_getpid(),
           (int)sys_getppid(),
           (int)sys_getpstate(),
           (int)sys_getpsize(),
           p->name); // Direct access to the kernel's process name

    // If you intended for the print to happen in user space, this
    // system call should instead return data, not print it.

    exit(0);
    return 0;
}
