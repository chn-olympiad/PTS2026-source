#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int tsk,N;
bool edge[505][505];
void init(int c,int t)
{
	tsk=c;
}
deque<int> pat;
bool vis[505];
int beg;
bool findLoop(int u,int fr)
{
	vis[u]=1;
	pat.push_back(u);
	for(int v=1;v<=N;++v) if(v!=fr&&edge[u][v])
	{
		if(vis[v]==1)
		{
			beg=v;
			return 1;
		}
		if(!vis[v]&&findLoop(v,u)) return 1;
	}
	vis[u]=0;
	pat.pop_back();
	return 0;
}
bool findPath(int u)
{
	pat.push_back(u);
	for(int v=u+1;v<=N;++v) if(edge[u][v])
	{
		if(!vis[v]&&findPath(v)) return 1;
	}
	if(pat.size()>=3) return 1;
	pat.pop_back();
	return 0;
}
void upd(int a,int b,int c)
{
	edge[a][b]^=1;
	edge[b][a]^=1;
	edge[a][c]^=1;
	edge[c][a]^=1;
	edge[b][c]^=1;
	edge[c][b]^=1;
}
vector<vector<int>> tmp;
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	N=n;
	for(int i=1;i<=n;++i)
		for(int j=1;j<=n;++j)
			edge[i][j]=edge[j][i]=1;
	for(int i=0;i<m;++i) edge[u[i]][v[i]]=edge[v[i]][u[i]]=0;
	//from incyde...
	if(k==3)
	{
		for(int i=1;i<=n;++i)
		{
			pat.clear();
			while(findLoop(i,0))
			{
				while(pat.front()!=beg) pat.pop_front();
				int x=pat.front();
				pat.pop_front();
				int y,z=pat.front();
				pat.pop_front();
				while(!pat.empty())
				{
					y=z;
					z=pat.front();
					pat.pop_front();
					vector<int> tmp2{x,y,z};
					sort(tmp2.begin(),tmp2.end());
					tmp.push_back(tmp2);
					upd(x,y,z);
				}
			}
		}
		for(int i=1;i<=n;++i)
		{
			while(findPath(i))
			{
				int x=pat.front();
				pat.pop_front();
				int y,z=pat.front();
				pat.pop_front();
				while(!pat.empty())
				{
					y=z;
					z=pat.front();
					pat.pop_front();
					vector<int> tmp2{x,y,z};
					sort(tmp2.begin(),tmp2.end());
					tmp.push_back(tmp2);
					upd(x,y,z);
				}
			}
		}
		int ans=0;
		for(int i=1;i<=n;++i)
			for(int j=i+1;j<=n;++j)
				if(edge[i][j]) ans++;
		report(n*(n-1)/2-ans);
		for(vector<int> x:tmp)
			invert(x);
	}
}
