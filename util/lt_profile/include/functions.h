/********************************************************
 * File that contains some parsing functions		*
 ********************************************************/

#ifndef __FUNCTIONS_H
#define __FUNCTIONS_H

#include <string.h>
#include <stdlib.h>

/****************************************************************
 * Function isIPAddress						*
 * 	Check if string contains IP address.port		* 
 *	Input: character array 					*
 * 	Output: int (1 yes, 0 no)				* 
 ****************************************************************/

int isIPAddress(char* c)
{
	int i, dots = 0;
	for (i=0;i<strlen(c);i++)
	{
		if (c[i] == '.')
			dots++;
		else if (!isdigit(c[i]) && dots<4)
			return 0;
	}
	if (dots == 4 || dots == 3) 
		return 1;
	else
		return 0;
}

/****************************************************************
 * Function parseIPAddress					*
 * 	convert IP address.port to IP address i.e. 		*
 *	filter out port number, also checkss for correct format	* 
 *	Input: source character array, dest character array 	*
 * 	Output: int (1 success, 0 failure)			* 
 ****************************************************************/

int parseIPAddress(char* IPA, char * temp)
{
  int i=0, j = 0, dots = 0;
  long val = 0;

  while(i<strlen(IPA) && dots<4)
  {
    if (IPA[i]=='.')
	dots++;
    else
	if (!isdigit(IPA[i]))
		return 0;
    if (dots == 4)
	break;
    temp[j++]=IPA[i++];
  }		
  temp[j]=0;
  return 1;
}

/****************************************************************
 * Function get_word						*
 * 	return one word from string 				*
 *	Input: source character array, int start position,	*
 *	dest character array 					*
 * 	Output: void						* 
 ****************************************************************/

void get_word(char* c, int* count, char* t)
{
	int j, i = *count;
	for(j=0;i<strlen(c) && !isspace(c[i]);t[j++]=c[i++]);	
	t[j]=0;
	*count = i;
}

/****************************************************************
 * Function eat_word						*
 * 	take out one word from string 				*
 *	Input: source character array, int start position	*
 * 	Output: void						* 
 ****************************************************************/

void eat_word(char* c, int* count)
{
	int i = *count;
	for(;i<strlen(c) && !isspace(c[i]);i++);	
	*count = i;
}

/****************************************************************
 * Function eat_space						*
 * 	take out spaces from string up to next word 		*
 *	Input: source character array, int start position	*
 * 	Output: void						* 
 ****************************************************************/

void eat_space(char* c, int* count)
{
	int i = *count;
	for(;i<strlen(c) && isspace(c[i]);i++);	
	*count = i;
}

#endif

