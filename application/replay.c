/* System includes */ 
#include <sys/time.h>
#include <signal.h> 
#include <errno.h>
#include <unistd.h>
#include <stdio.h>
#include <ctype.h>
#include <pthread.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>
#include <math.h>
#include <linux/types.h>
#include <sys/errno.h> 
#include <string.h> 
#include <sys/wait.h> 
#include <pthread.h>

/* Our includes */
#include "replay.h"
#include "monitor.h"
#include "functions.h"

/* Global time */
int starttime = 0;

/* Buffers that keep trace data */
#define BUF_SIZE 10000
#define MIN_SIZE 1000
char* udpbuffer[BUF_SIZE], *tcpbuffer[BUF_SIZE];

/* Tracefiles and related variables */
FILE* udpfile = NULL, *tcpfile = NULL;
int udpfilenum = 1, tcpfilenum = 1;
char tracedir[80];

/* Read and write indexes for buffers */
int udp_write_index = 0,tcp_write_index = 0;
int udp_read_index = 0,tcp_read_index = 0;

/* Is there any more data */
int udpmore = 1,tcpmore = 1;

/* Reads tracefile and puts it into buffer. Asumption is that tracefiles 
are generated using our sanitize tool from http://lasr.cs.ucla.edu/ddos/traces/public/sanitize/ */
void get_trace()
{
  char filename[80];
  printf("getting trace %d %d\n",udpfile,tcpfile);
  fflush(stdout);
  printf("udpmore %d tcpmore %d\n",udpmore,tcpmore);
  while(udpmore || tcpmore)
    {
      if (udpmore)
	{
	  printf("UDP1\n");
	  if ((((udp_write_index-udp_read_index + BUF_SIZE)%BUF_SIZE) < MIN_SIZE) && (udpmore == 1))
	    {
	      printf("UDP2");
	      /* Now it is time to refill buffer */
	      while((udp_write_index+1)%BUF_SIZE != udp_read_index && udpmore)
		{
		  if (udpfile!=NULL)
		    {
		      udpbuffer[udp_write_index] = malloc(255);
		      fgets(udpbuffer[udp_write_index],255,udpfile);
		      if (!feof(udpfile))
			{
			  udpbuffer[udp_write_index][strlen(udpbuffer[udp_write_index])-1]=0;
			  udp_write_index = (udp_write_index+1) % BUF_SIZE;
			}
		    }
		  if (!udpfile || feof(udpfile))
		    {
		      sprintf(filename,"%s/udp/file%d",tracedir,udpfilenum++);
		      printf("Opening %s\n",filename);
		      udpfile=fopen(filename,"r");
		      printf("Opened %d\n",udpfile);
		    }
		  if (udpfile == NULL)
		    {
		      printf("UDP file is null\n");
		      udpmore = 0;
		    }
		}
	    }
	}
      if (tcpmore)
	{
	  if ((((tcp_write_index-tcp_read_index + BUF_SIZE)%BUF_SIZE) < MIN_SIZE) && (tcpmore == 1))
	    {
	      printf("Filling tcp buffer\n");
	      /* Now it is time to refill buffer */
	      while((tcp_write_index+1)%BUF_SIZE != tcp_read_index && tcpmore)
		{
		  if (tcpfile!=NULL)
		    {
		      tcpbuffer[tcp_write_index] = malloc(255);
		      fgets(tcpbuffer[tcp_write_index],255,tcpfile);
		      if (!feof(tcpfile))
			{
			  tcpbuffer[tcp_write_index][strlen(tcpbuffer[tcp_write_index])-1]=0;
			  tcp_write_index = (tcp_write_index+1) % BUF_SIZE;
			}
		    }
		  if (!tcpfile || feof(tcpfile))
		    {
		      sprintf(filename,"%s/tcp/file%d",tracedir,tcpfilenum++);
		      printf("Opening %s\n",filename);
		      tcpfile=fopen(filename,"r");
		    }
		  if (tcpfile == NULL)
		      tcpmore = 0;
		}
	      printf("Filled\n");
	    }
	}
      usleep(1);
    }
}

/* Read data from trace buffers in time order, parse it and
   report to D-WARD */
void read_trace()
{
  double progstarttime, nowtime;
  double t1, t2;
  struct timeval tv;

  /* Wait for first read to finish */
  while((tcp_read_index == tcp_write_index) && (udp_read_index == udp_write_index))
      usleep(1);
  printf("Starting read\n");
  gettimeofday(&tv,0);
  progstarttime = tv.tv_sec + (double)tv.tv_usec/1000000;
  while(udpmore || tcpmore)
    {
      while(1)
	{
	  gettimeofday(&tv,0);
	  nowtime = tv.tv_sec + (double)tv.tv_usec/1000000;
	  if(udp_read_index == udp_write_index && udpmore)
	    {
	      printf("reading udp\n");
	      /* Wait to read more */
	      if (udpmore == 1)
		{
		  printf("udpmore %d\n",udpmore);
		  usleep(1);
		  continue;
		}
	    }
	  if(tcp_read_index == tcp_write_index && tcpmore)
	    {
	      printf("reading tcp\n");
	      /* Wait to read more */
	      if (tcpmore == 1)
		{
		  usleep(1);
		  continue;
		}
	    }
	  /* End of files and buffers */
	  if((udp_read_index == udp_write_index) && (tcp_read_index == tcp_write_index))
	    break;
	  t1 = t2 = -1;
	  /* Scan the packet time */
	  if (udp_read_index != udp_write_index 
		&& udpbuffer[udp_read_index] != 0)
	    sscanf(udpbuffer[udp_read_index],"%lf",&t1);
	  if (tcp_read_index != tcp_write_index 
	      && tcpbuffer[tcp_read_index] != 0)
	    sscanf(tcpbuffer[tcp_read_index],"%lf",&t2);
	  printf("t1 %f t2 %f time %f\n",t1,t2,nowtime-progstarttime);
	  /* Check for errors in tracefile format */
	  if ((t1<0) || (t2<0))
	    exit(1);
	  /* It is too early to play TCP or UDP packet */
	  if (((t1 > nowtime-progstarttime) && (t2 > nowtime-progstarttime)) || ((t1==-1) && (t2 == -1)))
	    break;
	  /* Time to play UDP */
	  if (t1 > -1 && (t2 == -1 || t1 < t2))
	    {
	      parse(udpbuffer[udp_read_index]);
	      free(udpbuffer[udp_read_index]);
	      udpbuffer[udp_read_index]=0;
	      udp_read_index = ((udp_read_index)+1)%BUF_SIZE;
	      continue;
	    }
	  /* Time to play TCP */
	  else
	    {
	      parse(tcpbuffer[tcp_read_index]);
	      free(tcpbuffer[tcp_read_index]);
	      tcpbuffer[tcp_read_index]=0;
	      tcp_read_index = ((tcp_read_index)+1)%BUF_SIZE;
	      continue;
	    }
	}
    }
}


/* Parses sanitized tcpdump output, then reports to D-WARD */
int parse(char* c)
{
	int counter = 0;
	char t[80], source[80], dest[80];
	char sport[80], dport[80];
	int source_port, dest_port, length;
	double timestamp;
	struct timeval tv;

	if (c==0)
		return 0;
	get_word(c,&counter,t);
	if (starttime == 0)
	  {
	    timestamp = 0;
	    starttime = strtod(t,0);
	  }
	else
	  timestamp = strtod(t,0);
	eat_space(c,&counter);
	get_word(c,&counter,t);
	strcpy(source, t);
	eat_space(c,&counter);
	get_word(c,&counter,t);
	strcpy(dest, t);
	eat_space(c,&counter);
	
	/* TCP or UDP */
	get_word(c,&counter,t);
	strcpy(sport,t);
	eat_space(c,&counter);
	get_word(c,&counter,t);
	strcpy(dport,t);
	/* Convert ports to numbers */
	if(isNumber(sport))
	  {
	    source_port = atoi(sport);
	  }
	else
	  {
	    fprintf(stderr,"%s not a number \n",sport);
	    return 0;	    
	  }
	
	if(isNumber(dport))
	  {
	    dest_port = atoi(dport);
	  }
	else 
	  {
	    fprintf(stderr,"%s not a number \n",dport);
	    return 0; 
	  }
	eat_space(c,&counter);
	get_word(c,&counter,t);
	if (!strcmp(t,"U"))
	  {
	    /* UDP packet */
	    eat_space(c,&counter);
	    get_word(c,&counter,t);
	    length = atoi(t);
	    gettimeofday(&tv,0);
	    report_monitor(tv.tv_sec+(double)tv.tv_usec/1000000,source,source_port, 
			   dest, dest_port, length,IPPROTO_UDP);
	  }
	else
	  {
	    /* TCP packet */
	    length = atoi(t);
	    eat_space(c,&counter);
	    get_word(c,&counter,t);	
	    gettimeofday(&tv,0);
	    report_monitor(tv.tv_sec+(double)tv.tv_usec/1000000,source,source_port, 
			   dest, dest_port, length,IPPROTO_TCP);
	  }
	return 1;
}



