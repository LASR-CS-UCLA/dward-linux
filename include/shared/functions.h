#ifndef __FUNCTIONS_H
#define __FUNCTIONS_H

#include <string.h>
#include <stdlib.h>


/* Does the string contain a number */
int isNumber(char* num)
{
  int i;
  for(i=0;i<strlen(num);i++)
    if (!isdigit(num[i]))
      return 0;
  return 1;
}

/* Check if string contains IP address.port */ 
int isIPAddress(char* c)
{
	int i, dots = 0;
	for (i=0;i<strlen(c);i++)
	{
	  if (c[i] == '.') 
	    dots++;
	  else if (c[i] == ':')
	    break;
	  else if (!isdigit(c[i]) && dots<4)
	    {
	      return 0;
	    }
	}
	if (dots == 4 || dots == 3) 
	  return 1;
	else
	  return 0;
}

/* Return one word from string */
void get_word(char* c, int* count, char* t)
{
	int j, i = *count;
	for(j=0;i<strlen(c) && !isspace(c[i]);t[j++]=c[i++]);	
	t[j]=0;
	*count = i;
}

/* Take out one word from string */
void eat_word(char* c, int* count)
{
	int i = *count;
	for(;i<strlen(c) && !isspace(c[i]);i++);	
	*count = i;
}

/* Take out spaces from string up to next word */
void eat_space(char* c, int* count)
{
	int i = *count;
	for(;i<strlen(c) && isspace(c[i]);i++);	
	*count = i;
}

/* Take out spaces from string */
void trim(char* c)
{
	int i = 0, j;
	for(j=0;j<strlen(c);j++)
	  if(!isspace(c[j]))
	    c[i++]=c[j];
	c[i]=0;
}

#endif









