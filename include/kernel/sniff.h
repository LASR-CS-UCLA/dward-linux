#ifndef __SNIFF_H
#define __SNIFF_H

#define BUF_LEN 100000

struct sniff {
	unsigned char* buffer;
	int* plen;
	int* packet_count;
};


/* Major device number */
#define SNIFF_MAJOR 147

#endif
