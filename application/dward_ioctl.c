#include <sys/ioctl.h>
#include "dward.h"

extern int dward_fd;

int getflow(unsigned int address1, int type)
{
  struct dward d;
  d.address1 = address1;
  d.type = type;
  return ioctl(dward_fd, DIO_GETFLOW, &d);
}

int getconn(unsigned int address1, unsigned int address2,
	    unsigned short port1, unsigned short port2, int type)
{
  struct dward d;
  d.address1 = address1;
  d.port1 = port1;
  d.address2 = address2;
  d.port2 = port2;
  d.type = type;
  return ioctl(dward_fd, DIO_GETCONN, &d);
}

int resetflow(unsigned int address1)
{
  struct dward d;
  d.address1 = address1;
  return ioctl(dward_fd, DIO_RSTFLOW, &d);
}

int resetconn(unsigned int address1, unsigned int address2,
	    unsigned short port1, unsigned short port2)
{
  struct dward d;
  d.address1 = address1;
  d.port1 = port1;
  d.address2 = address2;
  d.port2 = port2;
  return ioctl(dward_fd, DIO_RSTCONN, &d);
}

int addflow(unsigned int address1, int ratelimit)
{
  struct dward d;
  d.address1 = address1;
  d.ratelimit = ratelimit;
  return ioctl(dward_fd, DIO_ADDFLOW, &d);
}

int addconn(unsigned int address1, unsigned int address2,
	    unsigned short port1, unsigned short port2, int protocol)
{
  struct dward d;
  d.address1 = address1;
  d.port1 = port1;
  d.address2 = address2;
  d.port2 = port2;
  d.protocol = protocol;
  return ioctl(dward_fd, DIO_ADDCONN, &d);
}

int delflow(unsigned int address1)
{
  struct dward d;
  d.address1 = address1;
  return ioctl(dward_fd, DIO_DELFLOW, &d);
}

int delconn(unsigned int address1, unsigned int address2,
	    unsigned short port1, unsigned short port2)
{
  struct dward d;
  d.address1 = address1;
  d.port1 = port1;
  d.address2 = address2;
  d.port2 = port2;
  return ioctl(dward_fd, DIO_DELCONN, &d);
}

int getstats(int type)
{
  struct dward d;
  d.type = type;
  return ioctl(dward_fd, DIO_GETSTAT, &d);
}
