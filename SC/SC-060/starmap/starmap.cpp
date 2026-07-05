/*
没优化出来，绷不住了
只有 8pts 
*/
#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
struct bitst
{
	unsigned long long a[6];
	bitst(){memset(a,0,sizeof a);}
	bool operator[](const int &x)const {return a[x>>6]&(1<<(x&(63)));}
	void st(int x){a[x>>6]|=(1llu<<(x&(63)));}
	void iv(int x){a[x>>6]^=(1llu<<(x&(63)));}
	void clear(){memset(a,0,sizeof a);}
	bool operator<(const bitst &b)const
	{
		for(int i=5;i>=0;i--)
		{
			if(a[i]==b.a[i])
				continue;
			return a[i]>b.a[i];
		}
		return 0;
	}
};
void init(int c, int t){
    return;
}
int q[25][25];
int pre[1000010],num;
int nw;
bitst d;
int N;
int P;
int gt(int x,int y)
{
	return (x-1)*N+y;
}
void acoipp(int k)
{
	int change[25],tot=0;
	for(int j=0;j<N;j++)
	{
		if((pre[k]>>j)&1)
			change[++tot]=j+1;
	}
	for(int i=1;i<=tot;i++)
	{
		for(int j=i+1;j<=tot;j++)
		{
			if(d[gt(change[i],change[j])])
			{
				nw--;
			}
			else
			{
				nw++;
			}
			d.iv(gt(change[i],change[j]));
		}
	}
}
set<bitst>vis;
int ans;
void dfs(int u,int lst) 
{
	if(vis.find(d)!=vis.end()) return;
	vis.insert(d);
	ans=max(ans,nw);
	if(u>P)
	{
		return;
	}
	for(int i=lst;i<=num;i++)
	{
		acoipp(i);
		dfs(u+1,i+1);
		acoipp(i);
	}
}
vector<int>ret;
void pt(int x)
{
	ret.clear();
	for(int j=0;j<N;j++)
	{
		if((pre[x]>>j)&1)
		ret.push_back(j+1);
	}
	invert(ret);
	return;
}
bool out(int u,int lst) 
{
	if(vis.find(d)!=vis.end()) return 0;
	vis.insert(d);
	if(ans==nw)
	{
		return 1;
	}
	if(u>P)
	{
		return 0;
	}
	for(int i=lst;i<=num;i++)
	{
		acoipp(i);
		if(out(u+1,i+1))
		{
			pt(i);
			return 1;
		}
		acoipp(i);
	}
	return 0;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	P=p;
	N=n;
    if(n>18)
    {
    	report(m);
    	return;
	}
	vis.clear();
	num=0;
	nw=0;
	for(int i=0;i<(1<<n);i++)
	{
		if(__builtin_popcount(i)!=k) continue;
		pre[++num]=i;
	}
	d.clear();
	for(int i=0;i<m;i++)
	{
		if(!d[gt(u[i],v[i])]) nw++;
		d.st(gt(u[i],v[i]));
	}
	ans=nw;
	dfs(1,1);
	report(ans);
	vis.clear();
	out(1,1);
}