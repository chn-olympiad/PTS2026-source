#include "perm.h"
#include<iostream>
#include<vector> 
using namespace std;
const int N=1e5+5;
void init(int c, int t)
{
    return;
}
vector<int> perm(int n)
{
	vector<int> a(n);
    //query(0,n-1);
    int f=0;
    for(int i=0;i<n;i++)
    {
    	if(f!=0)
    	{
    		a[i]=i-f;
    		continue;
		}
    	if(query(i,i)==1)
    	{
    		a[i]=0;
    		f=i;
		}
		else
		{
			a[i]=n-i;
		}
	}
    return a;
}
