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

/* Define conn statistics constants */
#define CONN_GOOD_INACTIVE_PERIOD 360
#define CONN_TRAN_INACTIVE_PERIOD 5
#define CONN_HASH_SIZE 50003
#define CONN_REHASH_LOAD_FACTOR_HIGH 0.7
#define CONN_REHASH_LOAD_FACTOR_LOW 0.2
#define CONN_HASH_PURGE_INT 30
#define CONN_CLEAN_CHECK 1

/* Packet direction, OUT means sent from internal network
   to outside host, IN means received from outside host for internal
   network */
enum direction {IN, OUT, NONE};
#define SO_REUSEPORT 15

/* Generic reply packet */
#define MAX_TCP_HEADER	       160
#define TCP_HEADER_LEN          20
#define IP_HEADER_LEN           5

#endif







