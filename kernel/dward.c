#include <linux/types.h>
#include <linux/time.h>
#include <linux/config.h>  
#include <linux/malloc.h> 
#include <linux/vmalloc.h> 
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
#include <linux/errno.h>
#include <linux/fs.h>
#include <asm/uaccess.h>

#include "dward.h"

static ssize_t dward_write(struct file * file, const char * buf,
			   size_t count, loff_t *ppos)
{
  return(-EIO);
}

static ssize_t dward_read(struct file * file, char * buf,
			  size_t count, loff_t *ppos)
{
  return(-EIO);
}

static int dward_open(struct inode * inode, struct file * file)
{
  return(0);
}

static int dward_release(struct inode * inode, struct file * file)
{
  return(0);
}

static int dward_ioctl(struct inode *inode, struct file *file,
		       unsigned int cmd, unsigned long arg)
{
  struct dward parms;
  
  if (copy_from_user(&parms, (struct dward *)arg, sizeof(struct dward)))
    return(-EFAULT);
  switch (cmd) {
  case DIO_GETFLOW:
    return getflow(parms.address1,parms.type);
  case DIO_GETCONN:
    return getconn(parms.address1,parms.address2,
		   parms.port1, parms.port2,
		   parms.type);
  case DIO_RSTFLOW:
    return resetflow(parms.address1);
  case DIO_RSTCONN:
    return resetconn(parms.address1,parms.address2,
		     parms.port1, parms.port2);
  case DIO_ADDFLOW:
    return addflow(parms.address1,parms.ratelimit);
  case DIO_DELFLOW:
    return delflow(parms.address1);
  case DIO_ADDCONN:
    return addconn(parms.address1,parms.address2,
		   parms.port1, parms.port2,
		   parms.protocol);
  case DIO_DELCONN:
    return delconn(parms.address1,parms.address2,
		   parms.port1, parms.port2);
  case DIO_GETSTAT:
    return getstats(parms.type);
  default:
    return -2;
  }
}

static struct file_operations dward_fops = {
	owner:		THIS_MODULE,
	write:		dward_write,
	ioctl:		dward_ioctl,
	open:		dward_open,
	release:	dward_release,
	read:		dward_read,
};



