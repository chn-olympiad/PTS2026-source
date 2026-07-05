#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
mt19937 rnd(time(NULL));
const int M=505,N=200010;
int d[M],nd[M],tp,ck,s,cnt;bitset<M> b[M];bool vis[M];vector<int> o[N];
void init(int c,int t)
{
    return;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v)
{
	for(int i=1;i<=n;++i)d[i]=0,b[i].reset();
	for(int i=0;i<m;++i)
	{
		++d[u[i]],++d[v[i]];
		b[u[i]].set(v[i]),b[v[i]].set(u[i]);
	}
	tp=0,s=m,ck=0;
	if(k!=3&&n>18)
	{
		report(max(m,n*(n-1)/2-(n*(n-1)/2-m)%(k*(k-1)/2)));
		return;
	}
	vector<int> tmp;
	for(;tp<p&&ck<=N;)
	{
		tmp.clear();
		int x=1,now=0;
		cnt=0;
		for(int i=2;i<=n;++i)
			if(d[x]>d[i])x=i,cnt=1;
			else if(d[x]==d[i]&&(rnd()%(cnt+1)==0))x=i,++cnt;
		for(int i=1;i<=n;++i)nd[i]=0,vis[i]=0;
		tmp.push_back(x),vis[x]=1;
		for(int i=1;i<=n;++i)nd[i]=b[x][i];
		for(int i=1;i<k;++i)
		{
			x=0,cnt=0;
			for(int j=1;j<=n;++j)
				if(!vis[j]&&(!x||nd[j]<nd[x]))x=j,cnt=1;
				else if(!vis[j]&&(nd[j]==nd[x]&&(rnd()%(cnt+1)==0)))x=j,++cnt;
			tmp.push_back(x),vis[x]=1;
			for(int j=1;j<=n;++j)if(b[x][j])++nd[j];
			for(int j=0;j<i;++j)if(b[x][tmp[j]])--now;else ++now;
		}
		++ck;
		if(now<=0&&k==3)break;
		else if(now<0)continue;
		ck=0;
		s+=now,o[++tp]=tmp;
		for(int i=1;i<k;++i)
			for(int j=0;j<i;++j)
				if(b[tmp[i]][tmp[j]])
					--d[tmp[i]],--d[tmp[j]],b[tmp[i]].reset(tmp[j]),b[tmp[j]].reset(tmp[i]);
				else
					++d[tmp[i]],++d[tmp[j]],b[tmp[i]].set(tmp[j]),b[tmp[j]].set(tmp[i]);
	}
	report(s);
	for(int i=1;i<=tp;++i)invert(o[i]);
//    report(6);
//    invert(std::vector<int>{1, 3});
//    invert(std::vector<int>{1, 4});
//    invert(std::vector<int>{2, 4});
//    invert(std::vector<int>{3, 4});
}
