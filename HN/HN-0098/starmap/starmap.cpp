#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
queue<int>q[505];
bool vis[505][505];
int chk(int n)
{
	for(int i=1;i<=n;i++)
	{
		while(!q[i].empty()&&vis[i][q[i].front()]) q[i].pop();
		if(q[i].empty()) continue;
		int x=q[i].front();
		while(!q[i].empty()&&(vis[i][q[i].front()]||x==q[i].front())) q[i].pop();
		q[i].push(x);
		if(q[i].size()>=2) return i;
	}
	return 0;
}
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v)
{
	vector<vector<int> >ans;
	ans.clear();
	for(int i=1;i<=n;i++) 
	{
		while(!q[i].empty()) q[i].pop();
	}
	memset(vis,0,sizeof(vis));
	for(int i=1;i<=m;i++)
	{
		vis[u[i-1]][v[i-1]]=vis[v[i-1]][u[i-1]]=1;
	}
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<=n;j++)
		{
			if(i!=j&&!vis[i][j]) q[i].push(j);
		}
	}
	int pos=chk(n);
	while(pos)
	{
		int xx=0,xxx=0;
		while(!q[pos].empty())
		{
			if(vis[pos][q[pos].front()]||q[pos].front()==xx)
			{
				q[pos].pop();
				continue;
			}
			if(!xx) xx=q[pos].front();
			else
			{
				xxx=q[pos].front();
				ans.push_back(vector<int>{pos,xx,xxx});
				vis[pos][xx]=vis[pos][xxx]=vis[xx][pos]=vis[xxx][pos]=1;
				m+=2;
				if(vis[xx][xxx]) m--,vis[xx][xxx]=vis[xxx][xx]=0,q[xx].push(xxx),q[xxx].push(xx);
				else m++,vis[xx][xxx]=vis[xxx][xx]=1;
				xx=xxx=0;
				p--;
			}
			q[pos].pop();
		}
		if(xx) q[pos].push(xx);
		pos=chk(n);
	}
	report(m);
	if(p%2==0)
	{
		while(p--)
		{
			ans.push_back(vector<int>{1,2,3});
		}
	}
	for(auto i:ans) invert(i);
}
void init(int c,int t)
{
	
}
