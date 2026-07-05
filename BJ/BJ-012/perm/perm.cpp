#include "perm.h"
#include<stdio.h>
#include<string.h>
using namespace std;
const int NR=3e4+5;
void init(int c, int t) {
    return;
}
int f[NR];
bool fl[NR];
vector<int> perm(int n) {
	memset(fl,0,sizeof(fl));
	vector<int> res(n);
    int l=0,r=n-1;
    res[0]=query(1,n-1);
    res[n-1]=query(0,n-2);
    int L=l,R=r;
    if(res[0]>res[n-1]) ++l;
    else --r;
    int ct=0;
    fl[res[0]]=fl[res[n-1]]=1;
    while(l<r)
    {
    	if(res[L]>res[R])
    	{
    		int t=query(l+1,r);
    		if(t==res[L]) f[++ct]=l;
    		else
    		{
    			res[l]=t;
    			fl[t]=1;
    			L=l;
    		}
    	}
    	else
    	{
    		int t=query(l,r-1);
    		if(t==res[R]) f[++ct]=r;
    		else
    		{
    			res[r]=t;
    			fl[t]=1;
    			R=r;
    		}
    	}
    	if(res[L]>res[R]) ++l;
    	else --r;
    }
    int nw=0;
    for(int i=n-1;i>=0;--i)
    {
    	if(!fl[i])
    	{
    		res[f[++nw]]=i;
    	}
    }
    return res;
}