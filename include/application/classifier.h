#ifndef __CLASSIFIER_H
#define __CLASSIFIER_H

#include "hash.h"

/* Different types of attack */
#define NO_ATTACK    0
#define TCP_ATTACK   1
#define ICMP_ATTACK  2
#define UDP_ATTACK   3
#define OTHER_ATTACK 4
#define INCREASING_ATTACK 5

/* Functions defined in classifier.c */
void threshold_classify(struct hash_entry*);
void multiparam_classify(struct hash_entry*);
void hmm_classify(struct hash_entry*);
void protocol_classify(struct hash_entry*);

#endif
