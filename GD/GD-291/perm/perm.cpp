#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10,mod=1e9+7;
int mn[N],zp;
bool vis[N];
int mp;
void init(int c,int t){return;}
vector<int>perm(int n)
{
	zp=-1;
	for(int i=n-1;i>0;i--)
	{
		int x=query(0,i-1);
		mn[i]=x;
		if(x==0)
		{
			zp=i;
			break;
		}
	}
	if(zp==-1) zp=0,mn[0]=0;
	for(int i=0;i<zp;i++)
	{
		int x=query(i+1,n-1);
		mn[i]=x;
	}
	for(int i=0;i<n;i++) vis[i]=0;
	mp=n-1;
	vector<int>p(n);
	int p1=0,p2=n-1;
	p[0]=mn[0],p[n-1]=mn[n-1];
	vis[mn[0]]=vis[mn[n-1]]=1;
	while(p1!=zp||p2!=zp)
	{
		while(p1!=zp&&mn[p1+1]!=mn[p1]) p[p1+1]=mn[p1+1],vis[mn[p1+1]]=1,p1++;
		while(p2!=zp&&mn[p2-1]!=mn[p2]) p[p2-1]=mn[p2-1],vis[mn[p2-1]]=1,p2--;
		if(p1==zp&&p2==zp) break;
		while(vis[mp]) mp--;
		if(mn[p1]>mn[p2]) p[p1+1]=mp,p1++;
		else p[p2-1]=mp,p2--;
		vis[mp]=1;
	}
	return p;
}
/*
by Shellchen.
交互库实现是 n^3 的，难绷，对拍都拍不了，但我知道我是对的。
预期得分：100
*/ 
