/* File that contains some constants that 
   all other files use */

#ifndef __CONSTANTS_H
#define __CONSTANTS_H

#define FALSE 0
#define TRUE 1

/* Hash constants */
#define NOT_FOUND -1
#define EMPTY 0
#define VALID 1
#define DELETED 2

/* Packet direction, OUT means sent from internal network
   to outside host, IN means received from outside host for internal
   network */
enum direction {IN, OUT, NONE};
enum pack_type{SYN, SYNACK, ACK, DP, FIN, FINACK, RST};

/* Which part of statistics is queried, this is for kernel hashes */
#define RL             0
#define SENT_PACKETS   1
#define SENT_BYTES     2
#define REC_PACKETS    3
#define REC_BYTES      4
#define DROP_PACKETS   5
#define DROP_BYTES     6
#define PROTOCOL       7
#define SENT_BYTES_SEC 8
#define GOOD_BYTES     9
#define GOOD_BYTES_SEC 10
#define FORWARDED      11
#define GOODPUT        12
#define ATT_PACKETS    13
#define ATT_BYTES      14
#define FW_PACKETS     15
#define FW_BYTES       16
#define SYNS           17

/* Cumulative statistics */
#define GOOD_DROP      0
#define GOOD_PASS      1
#define BAD_DROP       2
#define BAD_PASS       3

/* Size of kernel statistics queue */
#define STAT_SIZE     20

#define SO_REUSEPORT 15

/* Generic reply packet */
#define MAX_TCP_HEADER	       160
#define TCP_HEADER_LEN          20
#define IP_HEADER_LEN           5

#endif







