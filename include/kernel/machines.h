#ifndef __MACHINES_H
#define __MACHINES_H

#include <linux/types.h>

enum os {WINDOWS, LINUX, FREEBSD, NOS};
 
#define MAX_DATA 100
#define MAX_SEQNUM 4294967295
#define MAX_MACHINES 256
#define WIN_FACTOR 260000
#define WIN_CONSTANT 20000
#define LIN_FACTOR 1020000
#define LIN_CONSTANT 100000
#define WIN_ERROR_MARGIN 1000
#define LIN_ERROR_MARGIN 100000000

struct machine
{
  __u32 address;
  __u16 port[MAX_DATA];
  __u32 seqnum[MAX_DATA];
  unsigned int time[MAX_DATA];
  int prev;
  int cur;
  int num_data;
  enum os os_type;
};

int find_port(struct machine* m, int p);
void delete_port(struct machine* m, int p);
int insert_data(struct machine* m, __u16 port, __u32 seqnum);
void init_machine(struct machine* m);
__u32 predict_seqnum(struct machine* m, int, int);
int classify_machine(struct machine* m);
int verify_prediction(__u32 prediction, __u32 real_value, enum os os_type);
int validate_data(struct machine* m, int index);

#endif









