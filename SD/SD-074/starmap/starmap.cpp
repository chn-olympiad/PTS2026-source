#include "starmap.h"
#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
using namespace std;
void init(int c,int t)
{
    return;
}
const int N=1010;
const int M=4e5;
int to[M],first[N],nxt[M],fa[N],tpedge;
vector<int>son[N];
bool book[N];
void addedge(int a,int b)
{
	tpedge++;
	to[tpedge]=b;
	nxt[tpedge]=first[a];
	first[a]=tpedge;
}
void pre(int x)
{
	for(int i=first[x];i;i=nxt[i])
	{
		int y=to[i];
		if(book[y])
			continue;
		fa[y]=x;
		book[y]=1;
		son[x].push_back(y);
		pre(y);
	}
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v)
{
	if(!(X&1))
	{
		if((MAX&1)!=(m&1))
		{
			report(MAX-1);
			return ;
		}
	}
	report(MAX);
}
