#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=507;
const int M=2e5+7;
void init(int c,int t)
{
	return;
}
int st[N],top;
int pid[N][N];
int cnt;
bitset<200>hs[M];
vector<int>all[M];
vector<int>out[M];
int nn;
void dfs(int x,int sy)
{
	if(!sy)
	{
		cnt++;
		all[cnt].clear();
		hs[cnt].reset();
		for(int i=1;i<=top;i++)
			all[cnt].push_back(st[i]);
		for(int i=1;i<=top;i++)
			for(int j=i+1;j<=top;j++)
				hs[cnt][pid[st[i]][st[j]]]=1;
		return;
	}
	if(x==nn+1)return;
	st[++top]=x;
	dfs(x+1,sy-1);
	top--;
	dfs(x+1,sy); 
}
mt19937 rnd(time(0));
int ans;
int stans[N],tpans;
int cb[N][N];
bitset<N>em[N];
void cg(int x,int y)
{
	em[x][y]=!em[x][y];
	em[y][x]=!em[y][x];
	cb[x][y]^=1;
	cb[y][x]^=1;
}
int pp[N];
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v)
{
	if(k==3)
	{
		for(int i=1;i<=n;i++)em[i].reset(),pp[i]=i;
		for(int i=1;i<=n;i++)
		{
			for(int j=1;j<=n;j++)
			{
				if(i!=j)
					em[i][j]=1;
			}
		}
		memset(cb,0,sizeof(cb));
		ans=m;
		int tot=0;
		for(int i=0;i<m;i++)
		{
			cg(u[i],v[i]);
		}
		while(p--)
		{
//			shuffle(pp+1,pp+1+n,rnd);
			int x=-1,y=-1,z=-1;
			for(int i=1;i<=n;i++)
			{
				x=pp[i];
				if(em[x].count())
				{
					for(int j=em[x]._Find_first();j!=em[x].size();j=em[x]._Find_next(j))
					{
						if(em[j].count()>=2)
						{
							y=j;
							break;
						}
					}
					if(y==-1)continue;
					break;
				}
			}
			if(y==-1)break;
			for(int i=em[y]._Find_first();i!=em[y].size();i=em[y]._Find_next(i))
			{
				if(i!=x)
				{
					z=i;
					break; 
				}
			}
//			cout<<x<<' '<<y<<' '<<z<<' '<<tot<<' '<<p<<"\n";
			out[++tot]={x,y,z};
			ans=ans-(cb[x][y]+cb[y][z]+cb[z][x])+((!cb[x][y])+(!cb[y][z])+(!cb[z][x]));
			cg(x,y);
			cg(y,z);
			cg(x,z);
		}
		report(ans);
		for(int i=1;i<=tot;i++)
			invert(out[i]);
		return;
	}
	tpans=ans=0;
	nn=n;
	top=cnt=0;
	int tot=0;
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			pid[j][i]=pid[i][j]=++tot;
	bitset<200>res;
	res.reset();
	for(int i=0;i<m;i++)
		res[pid[u[i]][v[i]]]=1;
	dfs(1,k);
	for(int i=1;i<=cnt;i++)
	{
		auto A=res;
		int nw=A.count();
		top=0;
		for(int j=i;j<=cnt;j++)
		{
			if((A^hs[j]).count()>nw&&top<p)
			{
				A^=hs[j];
				nw=A.count();
				st[++top]=j;
			}
		}
		if(nw>ans)
		{
			ans=nw;tpans=0;
			for(int j=1;j<=top;j++)
			{
				stans[++tpans]=st[j];
			}
		}
	}
	report(ans);
	for(int i=1;i<=tpans;i++)
	{
		invert(all[stans[i]]);
	}
}
