#ifndef __CHASH_H
#define __CHASH_H

#include "constants.h"
#include <linux/types.h>

/* Here we define type for connection key that 
   will be used for hashing */
struct conn_key
{
  unsigned int localIP;
  unsigned int foreignIP;
  unsigned short localport;
  unsigned short foreignport;
};

/* Connection record */
struct conn_stats{
  int protocol;
  int sentp;
  int sentB;
  int recp;
  int recB;
  int droppedp;
  int droppedB;
  int sum_sentp;
  int sum_sentB;
  int sum_recp;
  int sum_recB;
  int sum_droppedp;
  int sum_droppedB;
  int goodB;
  __u32 seqnum;
  __u32 acknum;
};

/* Functions defined in chash.c */
int conn_clean(struct conn_stats*);
int conn_compare(struct conn_key*, struct conn_key*);
unsigned long conn_hash1(struct conn_key*, unsigned long);
unsigned long conn_hash2(struct conn_key*, unsigned long);
void create_connhash();
int get_conn(unsigned int, unsigned int, unsigned short, unsigned short, int);
long insert_connection(unsigned int, unsigned int, unsigned short, unsigned short, int);
unsigned long find_connection(unsigned int, unsigned int, unsigned short, unsigned short);
void update_connection(unsigned int, unsigned int, unsigned short, 
		       unsigned short, int, enum direction,int,__u32,__u32);
int get_good(unsigned int, unsigned int, unsigned short, 
	      unsigned short);
void delete_connection(unsigned int, unsigned int, unsigned short, 
		       unsigned short);
void reset_conn(unsigned int, unsigned int, unsigned short, unsigned short);
void reset_conns();
void delete_connhash();
void update_conn_drop(unsigned int, unsigned int, unsigned short, unsigned short, int, int);

#endif
