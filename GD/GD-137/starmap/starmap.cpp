#include<bits/stdc++.h>
#include "starmap.h"
const int MAXN=505;
struct Edge{ 
	int v,nxt;
} e[MAXN*MAXN];
int head[MAXN],tot;
void e_add(int a,int b) 
{ 
	e[++tot].v=b;
	e[tot].nxt=head[a];
	head[a]=tot;
} 
void init(int c,int t) 
{ 
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
    return;
} 
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v) 
{ 
    for(int i=0;i<m;++i) 
    { 
    	e_add(u[i],v[i]);
    	e_add(v[i],u[i]);
	} 
	
} 
