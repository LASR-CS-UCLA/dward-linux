#ifndef __DWARD_H
#define __DWARD_H

/* Function prototypes from rl_deamon.c */
int getflow(unsigned int,int);
int getconn(unsigned int, unsigned int,
	    unsigned short, unsigned short,int);
int resetflow(unsigned int);
int resetconn(unsigned int, unsigned int,
	      unsigned short, unsigned short);
int addflow(unsigned int, int);
int delflow(unsigned int);
int addconn(unsigned int, unsigned int,
	    unsigned short, unsigned short, int);
int delconn(unsigned int, unsigned int,
	    unsigned short, unsigned short);
int getstats(int);

#define	DIO_GETFLOW	0
#define	DIO_GETCONN	1
#define	DIO_RSTFLOW	2
#define	DIO_RSTCONN	3
#define	DIO_ADDFLOW	4
#define	DIO_DELFLOW	5
#define	DIO_ADDCONN	6
#define	DIO_DELCONN	7
#define	DIO_GETSTAT	8

struct dward {
	unsigned int address1;
	unsigned int address2;
	int type;
	int protocol;
	int ratelimit;
	unsigned short port1;
	unsigned short port2;
};

/* Major device number */
#define DWARD_MAJOR 146

#endif
