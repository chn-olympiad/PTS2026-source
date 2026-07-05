#include<bits/stdc++.h>
using namespace std;
struct node
{
	int s,t,ox,oy,r;
}q[1000009];
int c,n,m;
pair<int,int> siz[1000009];
vector<int>e[1000009];
void dfs(int x,int fa)
{
	siz[x].first=1;
	if(e[x].size()==1&&e[x][0]==fa)
	{
		siz[x].second=1;
	}
	else
	{
		siz[x].second=0;
	}
	for(int i:e[x])
	{
		if(i==fa)
		{
			continue;
		}
		dfs(i,x);
		siz[x].first+=siz[i].first;
		siz[x].second+=siz[i].second;
	}
	return ;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	int x=0,y=0;
	for(int i=2;i<=n;i++)
	{
		cin>>x>>y;
		e[x].push_back(y);
		e[y].push_back(x);
	}
	cin>>m;
	for(int i=1;i<=m;i++)
	{
		cin>>q[i].s>>q[i].t>>q[i].ox>>q[i].oy>>q[i].r;
	}
	for(int i=1;i<=m;i++)
	{
		dfs(q[i].s,0);
		int fro=1;
		for(int j=1;j<=n;j++)
		{
			if(siz[j]>siz[q[i].t])
			{
				fro++;
			}
		}
		if(fro>q[i].r)
		{
			cout<<0<<'\n';
		}
		else
		{
			cout<<1<<'\n';
		}
	}
	return 0;
}
