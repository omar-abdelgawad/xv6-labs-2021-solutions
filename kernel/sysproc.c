#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "sysinfo.h"

uint64
sys_exit(void)
{
  int n;
  if(argint(0, &n) < 0)
    return -1;
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  if(argaddr(0, &p) < 0)
    return -1;
  return wait(p);
}

uint64
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

uint64
sys_trace(void){
  int n;
  if(argint(0, &n) < 0)
    return -1;
  myproc()->trace_mask = n;
  return 0;
}

uint64
get_free_memory(void);
uint64
get_total_no_processes(void);



uint64
sys_sysinfo(void){
  uint64 addr; // user pointer to struct sysinfo
  if(argaddr(0, &addr) < 0)
    return -1;
  // printf("sys_sysinfo: addr->%d\n",addr);
  struct proc *p = myproc();
  struct sysinfo s_info;
  // fill entries
  s_info.freemem = get_free_memory();
  s_info.nproc = get_total_no_processes();
  // printf("sys_sysinfo: freemem->%d, nproc->%d\n",s_info.freemem,s_info.nproc);
  int ret_copyout = copyout(p->pagetable, addr, (char *)&s_info, sizeof(s_info)) ;
  // printf("sys_sysinfo: ret_copyout->%d\n", ret_copyout);
  if(ret_copyout < 0)
    return -1;
  return 0;
}
