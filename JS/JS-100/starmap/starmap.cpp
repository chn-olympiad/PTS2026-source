#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init()
{
	return;
}
int _u,_v;
int head[400001],pos=0;
struct edge
{
	int u,v,nxt;
}e[400001];
void addedge(int u,int v)
{
	e[++pos]={u,v,head[u]};
	head[u]=pos;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
	for(int i=1;i<=m;i++)
	{
		cin>>_u>>_v;
		addedge(_u,_v);
		addedge(_v,_u);
	}
	report(n*(n-1)/2);
}
/*int main(){
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
	
	return 0;
}*/
