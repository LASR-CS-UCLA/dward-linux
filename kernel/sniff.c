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

#include "sniff.h"

static ssize_t sniff_write(struct file * file, const char * buf,
			   size_t count, loff_t *ppos)
{
  return(-EIO);
}

static ssize_t sniff_read(struct file * file, char * buf,
			  size_t count, loff_t *ppos)
{
  return(-EIO);
}

static int sniff_open(struct inode * inode, struct file * file)
{
  return(0);
}

static int sniff_release(struct inode * inode, struct file * file)
{
  return(0);
}

static int sniff_ioctl(struct inode *inode, struct file *file,
		       unsigned int cmd, unsigned long arg)
{
  struct sniff parms;
  
  if (copy_from_user(&parms, (struct sniff *)arg, sizeof(struct sniff)))
    return(-EFAULT);
  return read_buffer(parms.buffer, parms.plen, parms.packet_count);
}

static struct file_operations sniff_fops = {
	owner:		THIS_MODULE,
	write:		sniff_write,
	ioctl:		sniff_ioctl,
	open:		sniff_open,
	release:	sniff_release,
	read:		sniff_read,
};



