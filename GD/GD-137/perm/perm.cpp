#include<bits/stdc++.h>
#include "perm.h"
const int MAXN=3e4+5;
void init(int c,int T) 
{ 
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
    return;
} 
std::vector<int> perm(int n) 
{ 
	int p,answer[MAXN],id[MAXN];
	memset(id,-1,sizeof id);
	memset(answer,-1,sizeof answer);
    for(int i=n-2;i>=0;--i) 
    { 
    	int last=-1;
    	int x=query(0,i);
    	if(x!=last) answer[i+1]=x,id[x]=i+1;
    	last=x;
	} 
    for(int i=1;i<n;++i) 
    { 
    	int last=-1;
    	int x=query(i,n-1);
    	if(x!=last) answer[i-1]=x,id[x]=i-1;
    	last=x;
	} 
	p=0;
	for(int i=0;i<n;++i) 
	{ 
		if(answer[i]!=-1) continue;
		while(id[p]!=-1) ++p;
		answer[i]=p;
		id[p]=i;
	} 
	return std::vector<int>{answer,answer+n};
} 
