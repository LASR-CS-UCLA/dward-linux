/* File that contains some constants for statistics gathering
   on connections. Connection is defined as pair of IP addresses 
   and port numbers. */

#ifndef __CONN_STATS_H
#define __CONN_STATS_H

#include "constants.h"

/* Connection classification */
enum conn_class {GOOD, TRANSIENT, BAD};

/* Type of connection protocol */
enum conn_type {TCP=6, UDP=17, ICMP=1, OTHER=0};

/* TCP state */
enum TCP_state {SYN_SENT, SYN_ACK_SENT, ACK_SENT, DATA_IN, DATA_OUT, FIN_SENT, FIN_ACK_SENT, CLOSED, NOSTATE, ERROR};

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
  /* Last send time within interval to foreign peer */   
  double lst;			
  /* Last receive time within interval from foreign peer */
  double lrt;		
  /* Smoothed sent/rec packet ratio */
  double rto;
  /* Sending rate during previous rate limit */
  int srate;
  /* Time when this entry was last reset */
  long timestamp;
  /* Current connection classification */
  enum conn_class classification;
  /* Old connection classification, 
     for statistics gathering */
  enum conn_class old_classification;
  /* Connection protocol */
  enum conn_type protocol;
  /* Dropped packets */
  int droppedp;
  /* Is this a new connection */
  int new_connection;
  /* For red-teaming */
  int ID;
  /* TCP state */
  enum TCP_state tcp_state;
  int counter;
  /* Who initiated connection */
  enum direction conn_direction;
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
long add_conn(char*, char*, char*, char*, enum conn_type);
long add_conn_num(unsigned int,  unsigned int, short, short, enum conn_type);
int get_conn(char*, char*, short, short, int);
int update_conn(char*, char*, int, int, enum direction, 
		 int, enum conn_type, enum pack_type);
int update_conn_num(unsigned int,  unsigned int, short, short, 
		     enum direction, int, enum conn_type, enum pack_type);
void initialize_conns();
void connhash_cleanup(int);
void reset_connection(long);
char* print_proto(int);

#endif







