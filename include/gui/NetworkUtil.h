/* -*-  Mode:C++; c-basic-offset:2; tab-width:2; indent-tabs-mode:t -*- */

#include <sys/utsname.h>
#include <stdlib.h>
#include <sys/errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/select.h>
#include <dirent.h>
#include <netdb.h>
#include "Common.h"

#define Reply Request

int read_data(int, char *, int);
int write_data(int, char *, int);
void printIPAddress(long, char *);
int establish(int);
int get_connection(int);
void handle_connection(int*);
int call_socket(char *, int);
void InitializeStrings(char*);
void ConnectToServer();
int SendRequest(Request *, int);
int getSocketID();
int ReceiveReply(int, unsigned char *, int);
void GetMessage(char*);

/* Number of pending requests we can tolerate */
#define BACKLOG 5	      
#define MAXHOSTNAME 50
















