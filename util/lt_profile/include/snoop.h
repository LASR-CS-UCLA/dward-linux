/*******************************************************************
 * File that contains some constants for statistics gathering tool
 *******************************************************************/

#ifndef __SNOOP_H
#define __SNOOP_H

#define INTERVAL 300 			/* 5 min for statistics gathering */
#define MAX_CACHE_SIZE 200 		/* max number of cache entries */
#define UPLOAD_SIZE 1048576		/* Upload when trace file is larger than 1MB */

struct cache_struct
{
	char *address;			/* IP address */
	int received_from;		/* number of packets received from this address */
	int sent_to;			/* number of packets sent to this address */
	int received_bytes;		/* number of bytes received from this address */
	int sent_bytes;			/* number of bytes sent to this address */
	double send_interval;		/* interarrival time between successive packets 
					sent to this address*/
	double receive_interval;	/* interarrival time between successive packets 
					received from this address*/
	double lst;			/* last send time within interval to this address */
	double lrt;			/* last receive time within interval from this address */
};

#endif
