#ifndef __FHASH_H
#define __FHASH_H

#include "constants.h"

/* Flow record */
struct flow_stats{
  int rate_limit;
  int next_rate_limit;
  int syns_sent;
  int sentp;
  int sentB;
  int recp;
  int recB;
  int attp;
  int attB;
  int fwp;
  int fwB;
  int droppedp;
  int droppedB;
  int goodB;
  int sum_sentp;
  int sum_sentB;
  int sum_recp;
  int sum_recB;
  int sum_droppedp;
  int sum_droppedB;
  int sum_attp;
  int sum_attB;
  int sum_fwp;
  int sum_fwB;
  int goodB_old;
  unsigned int timestamp_sec;
  unsigned int timestamp_usec;
};

/* Functions declared in fhash.c */
int flow_clean(struct flow_stats*);
int flow_compare(unsigned int*, unsigned int*);
unsigned long flow_hash1(unsigned int*, unsigned long);
unsigned long flow_hash2(unsigned int*, unsigned long);
void create_flowhash();
int get_flow(unsigned int, int);
unsigned int get_timestamp_sec(unsigned int);
unsigned int get_timestamp_usec(unsigned int);
long find_flow(unsigned int);
long insert_rate_limit(unsigned int, int);
void update_flow(unsigned int, int, enum direction, int, int);
void update_flow_drop(unsigned int, int, int);
void update_flow_good(unsigned int, int);
void reset_flow(unsigned int);
void delete_rate_limit(unsigned int);
void reset_flows();
void delete_flowhash();

#endif









