#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int C;
void init(int c, int t)
{
	C=c;
}

int f[114514];
bool g0[505][505];
set<int> g[505];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
	if(C>=5&&C<=7)
	{
		for(int i=1;i<=n;i++)f[i]=n-1,g[i].clear();
		memset(g0,0,sizeof(g0));
		for(int i=0;i<m;i++)f[u[i]]--,f[v[i]]--,g0[u[i]][v[i]]=g0[v[i]][u[i]]=1;
		for(int i=1;i<=n;i++)for(int j=1;j<i;j++)if(!g0[i][j])g[i].insert(j),g[j].insert(i);
		int ans=n*(n-1);
		priority_queue<pair<int,int> > q,q2;
		for(int i=1;i<=n;i++)
		{
			if(f[i]>1)q.push({f[i],i});
			if(f[i]&1)ans--;
		}
		ans>>=1;
		report(ans);int cnt=0;
		while(!q.empty())
		{
			const auto pr=q.top();
			q.pop();
			if(!q2.empty()&&pr==q2.top())
			{
				q2.pop();
				continue;
			}
			const int &p=pr.second;
			const int x=*g[p].begin(),y=*(++g[p].begin());
			g[p].erase(g[p].begin()),g[p].erase(g[p].begin());
			invert(vector<int>{p,x,y});
			g[x].erase(g[x].find(p)),g[y].erase(g[y].find(p));
			f[p]-=2;
			if(f[p]>1)q.push({f[p],p});
			if(g[x].find(y)==g[x].end())g[x].insert(y),g[y].insert(x);
			else
			{
				g[x].erase(g[x].find(y));
				g[y].erase(g[y].find(x));
				q2.push({f[x],x}),q2.push({f[y],y});
				f[x]-=2,f[y]-=2;
				if(f[x]>1)q.push({f[x],x});
				if(f[y]>1)q.push({f[y],y});
			}
		}
		return;
	}
}
