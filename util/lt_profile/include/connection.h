/* File that contains some constants for statistics gathering
   on connections. Connection is defined as pair of IP addresses 
   and port numbers. */

#ifndef __CONNECTION_H
#define __CONNECTION_H

#include "constants.h"

/* Type of connection protocol */
enum conn_type {TCP=6, UDP=17, ICMP=1, OTHER=0, TELNET=-1,FTP=-2};

#define MAX_PACKETS 500

struct conn_stats
{
  /* Number of packets received from foreign peer */
  int received_from;		
  /* Number of packets sent to foreign peer */
  int sent_to;			
  /* Number of bytes received from foreign peer */
  int received_bytes;		
  /* Number of bytes sent to foreign peer */
  int sent_bytes;		
  /* Interarrival time between successive packets 
     sent to foreign peer */
  double send_interval;		
  /* Interarrival time between successive packets 
     received from foreign peer */ 
  double receive_interval;	
  /* Last activity time */   
  double lat;			
  /* Connection origination time */
  double cot;
  /* Protocol */
  enum conn_type protocol;		
  /* Who initiated connection */
  enum direction conn_direction;
  /* If it is TCP, is it Telnet-like or FTP like */
  enum conn_type tcp_type;

  /* Gather some dynamics data */
  int sent_packets[MAX_PACKETS];
  int rec_packets[MAX_PACKETS];
  double time_sent[MAX_PACKETS];
  double time_rec[MAX_PACKETS];

};

/* Here we define type for connection key that 
   will be used for hashing */
struct conn_key
{
  unsigned int localIP;
  unsigned int foreignIP;
  unsigned short localport;
  unsigned short foreignport;
};

/* Function prototypes, refer to conn_stats.c for descriptions */
int conn_clean(struct conn_stats*);
int conn_compare(struct conn_key*, struct conn_key*);
unsigned long conn_hash1(struct conn_key*, unsigned long);
unsigned long conn_hash2(struct conn_key*, unsigned long);
void clean_conn_hash();
long find_conn(char *, char*, char*, char*);
long find_conn_num(unsigned int,  unsigned int, short, short);
long add_conn(char*, char*, char*, char*, enum conn_type, double);
long add_conn_num(unsigned int,  unsigned int, short, short,
		  enum conn_type, double);
int get_conn(char*, char*, short, short, int);
int update_conn(char*, char*, int, int, enum direction, 
		 int, enum conn_type, double);
int update_conn_num(unsigned int,  unsigned int, short, short, 
		     enum direction, int, enum conn_type, double);
void initialize_conns();
void connhash_cleanup(int);
char* print_proto(int);
void print_conn_statistics(FILE*);

#endif







