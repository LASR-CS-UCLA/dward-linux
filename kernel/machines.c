#include <linux/time.h>
#include <linux/config.h>  
#include <linux/slab.h> 
#include <linux/mm.h> 
#include <linux/module.h>
#include <linux/kernel.h>
#include <asm/types.h> 
#include <linux/stddef.h> 
#include <linux/types.h> 
#include <linux/netfilter.h> 
#include <linux/netfilter_ipv4.h> 
#include <linux/skbuff.h> 
#include <linux/in.h> 
#include <linux/ip.h> 
#include <linux/tcp.h> 
#include <linux/udp.h> 
#include <linux/icmp.h> 
#include <linux/netdevice.h> 
#include <linux/if_ether.h> 
#include <sys/syscall.h>  
#include <linux/sched.h>
#include <linux/timer.h>
#include <linux/types.h> 
#include <linux/netfilter.h> 
#include <linux/netfilter_ipv4.h> 
#include <linux/skbuff.h>
#include <linux/unistd.h>
#include <asm/semaphore.h>
#include <endian.h>
#include <unistd.h>
#include <linux/devfs_fs_kernel.h>
#include <net/checksum.h>

#include "machines.h"
#include "constants.h"

/* Transform 32-bit network address 
   into dotted notation */
void ntoa(__u32 address, char* temp)
{
  __u32 host_order = ntohl(address);
  int pos = 0;
  int div = 16777216;
  printk("processing address %u\n",address);
  while(div)
    {
      int n = host_order/div;
      host_order = host_order % div;
      if (div>1)
	pos += sprintf(temp+pos,"%d.",n);
      else
	pos += sprintf(temp+pos,"%d",n);
      div = div/256;
    }
}

int find_port(struct machine* m, int p)
{
  int i;
  for(i=0;i<MAX_DATA;i++)
    if(m->port[i] == p)
      return i;
  return NOT_FOUND;
}

void delete_port(struct machine* m, int p)
{
  int i;
  for(i=0;i<MAX_DATA;i++)
    if(m->port[i] == p)
    {
      m->port[i] = 0;
      m->num_data--;
      return;
    }
}

int insert_data(struct machine* m, __u16 port, __u32 seqnum)
{
 int i;
 for(i=0;i<MAX_DATA;i++)
   /* If found an empty slot, insert data */
   if(m->port[i] == 0)
     {
       struct timeval tv;
       do_gettimeofday(&tv);
       m->port[i] = port;
       m->seqnum[i] = seqnum;
       m->time[i] = tv.tv_sec;
       return i;
     }
 return NOT_FOUND;
}

int validate_data(struct machine* m, int index)
{
  printk("Validated data %d\n",index);
  m->prev = m->cur;
  m->cur = index;
  m->num_data++;
  return index;
}

void init_machine(struct machine* m)
{
  int i;
  for(i=0;i<MAX_DATA;i++)
    m->port[i] = 0;
  m->num_data = 0;
  m->os_type = NOS;
}

int classify_machine(struct machine* m)
{
  if (m->num_data >= 2)
    {
      __u32 prediction;
      /* First assume system is Windows */
      m->os_type = WINDOWS;
      prediction = predict_seqnum(m, m->prev, m->time[m->cur]);
      if (verify_prediction(prediction, m->seqnum[m->cur],m->os_type))
	{
	  char temp[17];
	  ntoa(m->address, temp);
	  printk("Machine %s classified as Windows\n",temp);
	  return 1;
	}
      /* Then assume it is Linux */
      m->os_type = LINUX;
      prediction = predict_seqnum(m, m->prev, m->time[m->cur]);
      if (verify_prediction(prediction, m->seqnum[m->cur],m->os_type))
	{
	  char temp[17];
	  ntoa(m->address, temp);
	  printk("Machine %s classified as Linux\n",temp);
	  //printk("Machine classified as Linux\n");
	  return 1;
	}
      /* Else it is FreeBSD */
      m->os_type = FREEBSD;
      printk("Could not classify prev %u current %u prediction %u\n",
	     m->seqnum[m->prev],  m->seqnum[m->cur], prediction);
      return 1;
    }
  return 0;
}

int verify_prediction(__u32 prediction, __u32 real_value, enum os os_type)
{
  __u32 em, diff;
  if(os_type == WINDOWS)
    em = WIN_ERROR_MARGIN;
  else
    em = LIN_ERROR_MARGIN;
  diff = abs(real_value - prediction);
  /* Check for wraparound */
  if (((MAX_SEQNUM - prediction < em) && (real_value < em)) ||
      ((MAX_SEQNUM - real_value < em) && (prediction < em)))
    diff = abs(MAX_SEQNUM - diff);
  if(diff < em)
    return 1;
  else
    printk("Could not verify difference is %u real value %u predicted %u should be %u, type %d\n",
	  diff,real_value, prediction,em,os_type);
    return 0;
}

__u32 predict_seqnum(struct machine* m, int index, int time)
{
  __u32 prediction;
  if (m->os_type == WINDOWS)
    {
      prediction = m->seqnum[index] + 
	(time - m->time[index])*WIN_FACTOR 
      + WIN_CONSTANT;
      if (prediction > MAX_SEQNUM)
	prediction = WIN_CONSTANT;
      return prediction;
    }
  else if(m->os_type == LINUX)
    {
      prediction = m->seqnum[index] + 
	(time-m->time[index])*LIN_FACTOR 
	+ LIN_CONSTANT;
      if (prediction > MAX_SEQNUM)
	prediction = LIN_CONSTANT;
      return prediction;
    }
  else 
    return 0;
}





