/* System includes */
#include <stdio.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/timex.h>
#include <sys/timeb.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* Our includes */
#include "hash.h"
#include "constants.h"
#include "connection.h"

char* direction[3]={"IN","OUT","NONE"};
char* type[3]={"FTP","TELNET","NONE"};


/* Statistics hash */
struct hash_table* ConnHash; 

/* Print connection protocol */
char* print_proto(int num)
{
  if (num == TCP)
    return "TCP";
  else if (num == UDP)
    return "UDP";
  else if (num == ICMP)
    return "ICMP";
  else
    return "OTHER";
}

/* Hash related functions we need to define */
int conn_clean(struct conn_stats* data)
{
  /* Never clean entries */
    return 0;
}

int conn_compare(struct conn_key* k1, struct conn_key* k2)
{
  if (k1 == NULL || k2 == NULL)
    return FALSE;
  if (k1->localIP == k2->localIP &&
      k1->foreignIP == k2->foreignIP &&
      k1->localport == k2->localport &&
      k1->foreignport == k2->foreignport)
    return TRUE;
  else
    return FALSE;
}

unsigned long conn_hash1(struct conn_key* k, unsigned long size)
{
  /* Here we just hash sum of fields */
  return (k->localIP % size + k->foreignIP % size 
	  + k->localport + k->foreignport) % size;
}

unsigned long conn_hash2(struct conn_key* k, unsigned long size)
{
  /* Here we just hash sum of fields */
  return (1+conn_hash1(k,size-1));
}
/* End of required hash related functions */


/* Both find functions are unsafe to use since they 
   return index to the entry that can be changed
   any moment due to rehashing or parallel access
   by other process */

/* Finds given connection in hash, 
   really just masks the fact that 
   we use hash for statistics bookkeeping 
   input: IP addresses and ports in char array 
   (addresses in dotted notation)			       
   output: index (-1 not found)	*/
long find_conn(char *address1, char* address2, char* port1, char* port2)
{
  struct in_addr in;  
  unsigned long a1, a2;
  int p1, p2;
  inet_aton(address1,&in);
  a1 = in.s_addr;
  inet_aton(address2,&in);
  a2 = in.s_addr;
  p1 = atoi(port1);
  p2 = atoi(port2);
  return find_conn_num(a1,a2,p1,p2); 
}

/* Finds given connection in numeric form, 
   really just masks the fact that 
   we use hash for statistics bookkeeping 
   input: unsigned int IP addresses, short ports 			       
   output: index (-1 not found)	*/
long find_conn_num(unsigned int address1,  unsigned int address2, 
		   short port1, short port2)
{
  long index;
  struct conn_key key;

  /* Create connection key */
  key.localIP = address1;
  key.foreignIP = address2;
  key.localport = port1;
  key.foreignport = port2;
  index = find(&key,ConnHash);
  return index;
}

/* Add connection to cache, return index 
   input: IP addresses and ports in char array 
   (addresses in dotted notation), protocol			       
   output: index (-1 not able to add) */ 
long add_conn(char* address1, char* address2, char* port1, char* port2,
	      enum conn_type proto, double timestamp)
{
  struct in_addr in;  
  unsigned long a1, a2;
  int p1, p2;
  inet_aton(address1,&in);
  a1 = in.s_addr;
  inet_aton(address2,&in);
  a2 = in.s_addr;
  p1 = atoi(port1);
  p2 = atoi(port2);
  return add_conn_num(a1,a2,p1,p2,proto,timestamp);
}

/* Add connection to hash, return index 
   input: unsigned int IP addresses, short ports 			       
   output: index (-1 not found)	*/
long add_conn_num(unsigned int address1,  unsigned int address2, 
		   short port1, short port2, enum conn_type proto,
		  double timestamp)
{
  long index,i;
  struct conn_stats data;
  struct conn_key key;

  /* Create connection key */
  key.localIP = address1;
  key.foreignIP = address2;
  key.localport = port1;
  key.foreignport = port2;

  /* create and initialize conn structure */
  data.sent_to = 0;
  data.received_from = 0;
  data.sent_bytes = 0;
  data.received_bytes = 0;
  data.protocol = proto;
  data.conn_direction = NONE;
  data.tcp_type = OTHER;

  data.cot = timestamp;
  data.lat = data.cot;

  index = insert(&key,ConnHash, &data, sizeof(struct conn_stats));

  /* If hash is close to full and can not grow anymore
     apply drastic cleaning measures to reduce number 
     of full entries */
  if (ConnHash->FULL_ALERT)
    {
      /* Just print error message and exit */
      fprintf(stderr, "Connection hash is full!\n");
      exit(1);
    }
  return index;
}


/* When monitoring function captures packet 
   it invokes update_conn to update conn statistics.
   Notice that real statistics for sent packets are
   updated here but will be corrected when rate-limit
   outcome becomes known. Classification module will query 
   this prior to classifying the conn. 
   direction (IN - incoming wrto police address set,
   OUT - outoging wrto police address set), number of
   bytes in packet (including packet header),
   connection protocol */
int update_conn(char* address1, char* address2,
		int port1, int port2, 
		enum direction dir, int bytes, 
		enum conn_type proto,double timestamp)
{
  struct in_addr in;  
  unsigned long a1, a2;
  inet_aton(address1,&in);
  a1 = in.s_addr;
  inet_aton(address2,&in);
  a2 = in.s_addr;
  return update_conn_num(a1, a2, port1, port2, dir, bytes, proto, timestamp);
}

/* Updates connection statistics for given address
   input: unsigned int IP addresses, short ports
   direction (IN - incoming wrto police address set,
   OUT - outoging wrto police address set), number of
   bytes in packet (including packet header), 
   connection protocol */
int update_conn_num(unsigned int address1,  unsigned int address2, 
		    short port1, short port2, enum direction dir, 
		    int bytes, enum conn_type proto, double timestamp)
{
  long index;
  struct conn_stats* cs;
  double curtime;
  struct conn_key key;
  
  
  /* Create connection key */
  key.localIP = address1;
  key.foreignIP = address2;
  key.localport = port1;
  key.foreignport = port2;
  
  index = find(&key,ConnHash);
  /* If entry does not exist, add it */
  if (index == NOT_FOUND)
    {
      struct conn_stats data;
      struct conn_key key;
      
      /* Create connection key */
      key.localIP = address1;
      key.foreignIP = address2;
      key.localport = port1;
      key.foreignport = port2;
      
      /* Create and initialize conn structure */
      data.sent_to = 0;
      data.received_from = 0;
      data.sent_bytes = 0;
      data.received_bytes = 0;
      data.protocol = proto;
      data.cot = timestamp;
      data.lat = data.cot;
      data.tcp_type = OTHER;
      data.conn_direction = dir;
      index = insert(&key,ConnHash, &data, sizeof(struct conn_stats));
      
      /* If hash is close to full and can not grow anymore
	 apply drastic cleaning measures to reduce number 
	 of full entries */
      if (ConnHash->FULL_ALERT)
	{
	  /* Just print error message and exit */
	  fprintf(stderr, "Connection hash is full!\n");
	  exit(1);
	}
      
    }  

  /* Update entry */
  cs = (struct conn_stats*)ConnHash->entries[index].data;
  curtime = timestamp;
  if (dir == IN)
    {
      /* Incoming packet to police address set,
	 update received packet statistics */
      cs->received_bytes += bytes;
      cs->lat = curtime;
      if (cs->received_from < MAX_PACKETS)
	{
	  cs->rec_packets[cs->received_from] = bytes;
	  cs->time_rec[cs->received_from] = timestamp;
	}
      cs->received_from ++;
    }
  else
    {	
      /* Sent packet from police address set,
	 update sent packet statistics */
      cs->sent_bytes += bytes;
      cs->lat = curtime;
      if (cs->sent_to < MAX_PACKETS)
	{
	  cs->sent_packets[cs->sent_to] = bytes;
	  cs->time_sent[cs->sent_to] = timestamp;
	}
      cs->sent_to++;
    }
  return index;
}

/* Function that deletes hash related variables in case of
   interrupted operaton */
void connhash_cleanup(int signo)
{
  free(ConnHash->entries);
  free(ConnHash);
}

/* Initializing statistics hash */
void initialize_conns()
{
  /* Create hash with same min and max size to avoid rehashing
     since we did not use locks for any operation */
  create_hash(&ConnHash, CONN_HASH_SIZE, CONN_HASH_SIZE,
	      CONN_HASH_SIZE, CONN_REHASH_LOAD_FACTOR_HIGH, 
	      CONN_REHASH_LOAD_FACTOR_LOW,  
	      sizeof(struct conn_key),
	      (int (*)(void*))conn_clean, 
	      (int (*)(void*,void*))conn_compare, 
	      (unsigned long (*)(void*,unsigned long))conn_hash1,
	      (unsigned long (*)(void*,unsigned long))conn_hash2);
}

void print_conn_statistics(FILE* outfile)
{
  int i,k;
  int tcp_conns=0, udp_conns=0, icmp_conns=0;
  int tcp_bytes = 0, udp_bytes = 0, 
    icmp_packets = 0, icmp_bytes = 0, sport, dport;
  int telnet = 0, ftp = 0,
    telnet_bytes=0, ftp_bytes=0, bytes=0;
  int* ordered_array, arsize=0;
  int TELNET_LIMIT_B = 100000, TELNET_LIMIT_P = 100, total = 0, BLIMIT = 100, PLIMIT=10;
  float duration, bps, pps;
  double bt;
  FILE* file;
  char filename[200];

  ordered_array = malloc(ConnHash->filled*sizeof(int));

  for(i=0;i<ConnHash->size;i++)
    if (ConnHash->entries[i].state == VALID)
      {
	struct conn_stats* cs = 
	  (struct conn_stats*)ConnHash->entries[i].data;

	/* Only consider meaningful connections */
	if(cs->sent_bytes > BLIMIT && cs->received_bytes > BLIMIT &&
	   (cs->sent_to > PLIMIT || cs->received_from > PLIMIT))
	  {
	    total++;
	    if(arsize==0)
	      {
		ordered_array[arsize++] = i;
	      }
	    else
	      {
		int k;
		/* Insert connection in the array in sorted manner */ 
		for(k=0;k<arsize;k++)
		  {
		    struct conn_stats* csar = 
		      (struct conn_stats*)ConnHash->entries[ordered_array[k]].data;
		    if(cs->cot < csar->cot)
		      break;
		  }
		if(k<arsize)
		  {
		    int prev = i, j, temp;
		    for(j=k;j<arsize;j++)
		      {
			temp = ordered_array[j];
			ordered_array[j] = prev;
			prev = temp;
		      }
		    ordered_array[arsize++] = prev;
		  }
		else
		  {
		    ordered_array[arsize++] = i;
		  }
	      }
	  }
      }
  
  fprintf(outfile, "Connections %d\n",total);
  
  for(i=0;i<arsize;i++)
    {
      struct conn_key* key = 
	(struct conn_key*)ConnHash->entries[ordered_array[i]].key;
      struct conn_stats* cs = 
	(struct conn_stats*)ConnHash->entries[ordered_array[i]].data;
      struct in_addr in;
      char source[17],dest[17];
      
      if(i==0)
	bt = cs->cot;
      
      in.s_addr = key->localIP;
      strcpy(source,inet_ntoa(in));
      in.s_addr = key->foreignIP;
      strcpy(dest,inet_ntoa(in));
      
      duration = cs->lat - cs->cot;
      if(duration < 1)
	duration = 1;
      
      if (cs->protocol == TCP)
	{
	  tcp_conns++;
	  tcp_bytes+=cs->sent_bytes;
	  if(cs->sent_bytes > cs->received_bytes)
	    {
	      bps = cs->sent_bytes/duration;
	      pps = cs->sent_to/duration;
	      cs->conn_direction = OUT;
	    }
	  else
	    {
	      bps = cs->received_bytes/duration;
	      pps = cs->received_from/duration;
	      cs->conn_direction = IN;
	    }


	  if(bps < TELNET_LIMIT_B && pps < TELNET_LIMIT_P)
	    {
	      cs->tcp_type = TELNET;
	      telnet++;
	      telnet_bytes+=cs->sent_bytes;
	    }
	  else
	    {
	      cs->tcp_type = FTP;
	      ftp++;
	      ftp_bytes+=cs->sent_bytes;
	    }
	}
      else if (cs->protocol == ICMP)
	{
	  icmp_conns++;
	  icmp_packets++;
	  icmp_bytes +=cs->sent_bytes;
	}
      else
	{
	  udp_conns++;
	  udp_bytes+=cs->sent_bytes;
	}
      sport = key->localport;
      dport = key->foreignport;
      fprintf(outfile,"%f %f %s %d %s %d %s %s ",
	      floor(cs->cot - bt), duration, source,key->localport,dest,key->foreignport,
	      print_proto(cs->protocol),direction[cs->conn_direction]);
      fprintf(outfile,"%d %d %d %d %f %f %f %f %s %f %f\n",
	      cs->sent_to, cs->sent_bytes, cs->received_from, cs->received_bytes, 
	      (double)cs->sent_bytes/duration, (double)cs->received_bytes/duration, 
	      (double)cs->sent_bytes/cs->sent_to, (double)cs->received_bytes/cs->received_from, type[2+cs->tcp_type], cs->cot, cs->lat);

      if(cs->protocol == TCP)
	sprintf(filename,"pst/%s-%d-%s-%d-%s-sent",source,sport,dest,dport,type[2+cs->tcp_type]);
      else if(cs->protocol == UDP)
	sprintf(filename,"pst/%s-%d-%s-%d-UDP-sent",source,sport,dest,dport);
      else
	sprintf(filename,"pst/%s-%d-%s-%d-ICMP-sent",source,sport,dest,dport);

      file = fopen(filename,"w");
      for(k=0;k < cs->sent_to && k < MAX_PACKETS;k++)
	  fprintf(file,"%f %d\n",cs->time_sent[k],cs->sent_packets[k]);
      fclose(file);

      if(cs->protocol == TCP)
	sprintf(filename,"pst/%s-%d-%s-%d-%s-rec",source,sport,dest,dport,type[2+cs->tcp_type]);
      else if(cs->protocol == UDP)
	sprintf(filename,"pst/%s-%d-%s-%d-UDP-rec",source,sport,dest,dport);
      else
	sprintf(filename,"pst/%s-%d-%s-%d-ICMP-rec",source,sport,dest,dport);

      file = fopen(filename,"w");
      for(k=0;k < cs->received_from && k < MAX_PACKETS;k++)
	fprintf(file,"%f %d\n",cs->time_rec[k],cs->rec_packets[k]);
      fclose(file);
    }
  bytes = tcp_bytes+udp_bytes+icmp_bytes;
  fprintf(outfile,"Tcp connections %d udp %d icmp %d\n",tcp_conns, udp_conns, icmp_conns);
  fprintf(outfile,"tcprto %f, udprto%f, icmp_rto %f\n",(double)tcp_bytes/bytes,
	   (double)udp_bytes/bytes, (double)icmp_bytes/bytes);
  fprintf(outfile,"Telnet %d bytes %d avgbpc %f ftp %d bytes %d avgbpc %f\n",
	  telnet, telnet_bytes, (double)telnet_bytes/telnet, ftp, ftp_bytes, (double)ftp_bytes/ftp);
  fclose(outfile);
}
















