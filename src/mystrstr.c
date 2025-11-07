#include "../inc/mystrstr.h"


//int  mystrstr(char str[],char sub[])//fiuction defintion
//{
//	int i=0,j=0,k=0,r=0,count=0;//DEclaration of integer variable
//	
//    for(i=0;i<500;i++)//loop will set upto null value entered
//	{
//		k=i;
//		count=0;
//		for(j=0;sub[j]!='\0';j++)//loop will set upto null value entered
//		{
//			if(str[k]==sub[j])//cheking the both characters are same or not
//			{
//				count++;//Incrementing
//			}
//			k++;
//		}
//		
//		
//		if(count==j)//checking both are equal or=0;r not if equal exectes below block
//		{
//			return 1;
//			
//		}
//	}
//return 0;
//}


/**
 * @brief Finds the starting index of the first occurrence of a substring in a string.
 * 
 * @param str1 The main string in which to search for the substring.
 * @param sub The substring to search for within the main string.
 * 
 * @return The starting index of the first occurrence of the substring in the main string, 
 *         or -1 if the substring is not found.
 */

int mystrstr(char str1[],char sub[])
{
	int i=0,j,k,p;
	while(sub[i])
		i++;
	for(j=0;str1[j];j++)
	{
		if(str1[j]==sub[0])
		{
			for(k=0,p=j;k<i;k++,p++)
			{
				if (str1[p] != sub[k])
					break;
			}
			if(k==i)
			return 1;
		}
	}
	return 0;
}