/* File that contains some constants rate limit
   component. Rate limit is imposed on teh aggregate
   flow to IP address */

#ifndef __RL_STATS_H
#define __RL_STATS_H

#include "constants.h" 

struct rl_stats
{
  /* Allowed Bytes per second */
  int rate_limit; 
};

/* Function prototypes, refer to implementation for descriptions */
int rl_clean(struct rl_stats*);
int rl_compare(unsigned int*, unsigned int*);
unsigned long rl_hash1(unsigned int*, unsigned long);
unsigned long rl_hash2(unsigned int*, unsigned long);
int find_rate_limit(char*);
int find_rate_limit_num(unsigned int);
long add_rate_limit(char*);
long add_rate_limit_num(unsigned int);
void update_rate_limit(char*, int);
void update_rate_limit_num(unsigned int, int);
void rlhash_cleanup(int);
void initialize_rl();
void delete_rate_limit(char*);
void delete_rate_limit_num(unsigned int);

#endif



