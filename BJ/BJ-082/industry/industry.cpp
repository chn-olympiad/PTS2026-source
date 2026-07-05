#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m,s,t,ox,oy,r;
vector<int>edge[N];
int vis[N];
vector<int>X,Y;
void solve1()
{
	int x,y;
	for(int i=1;i<n;i++)
	{
		cin>>x>>y;
		vis[x]++,vis[y]++;
	}
	int rt=0;
	for(int i=1;i<=n;i++)
		if(vis[i]==n-1)
			rt=i;
	cin>>m;
	int ans=0,f;
	for(int i=1;i<=m;i++)
	{
		cin>>s>>t>>ox>>oy>>r;
		X.clear(),Y.clear();
		if(!ox)X.push_back(s);
		else
		{
			if(s==t)X.push_back(s);
			else if(s==rt||t==rt)X.push_back(s),X.push_back(t);
			else X.push_back(s),X.push_back(t),X.push_back(rt);
		}
		if(!oy)Y.push_back(t);
		else
		{
			if(s==t)Y.push_back(s);
			else if(s==rt||t==rt)Y.push_back(s),Y.push_back(t);
			else Y.push_back(s),Y.push_back(t),Y.push_back(rt);
		}
		ans=0;
		for(int i=0;i<X.size();i++)
		{
			x=X[i];
			for(int j=0;j<Y.size();j++)
			{
				y=Y[j];
				if(x==rt)
				{
					if(y==rt)f=1;
					else f=2;
				}
				else
				{
					if(y==x)f=1;
					else if(y==rt)f=2;
					else f=3;
				}
				if(f<=r)ans++;
			}
		}
		cout<<ans<<'\n';
	}
	return;
}
int f[N][25],dep[N];
void dfs(int u,int fa)
{
	f[u][0]=fa;
	for(int i=1;i<=20;i++)f[u][i]=f[f[u][i-1]][i-1];
	dep[u]=dep[fa]+1;
	for(int i=0;i<edge[u].size();i++)
	{
		int v=edge[u][i];
		if(v==fa)continue;
		dfs(v,u);
	}
	return;
}
int LCA(int x,int y)
{
	if(dep[x]<dep[y])swap(x,y);
	for(int i=20;i>=0;i--)
		if((1<<i)<=dep[x]-dep[y])
			x=f[x][i];
	if(x==y)return x;
	for(int i=20;i>=0;i--)
		if(f[x][i]!=f[y][i])
			x=f[x][i],y=f[y][i];
	return f[x][0];
}
void solve2()
{
	dfs(1,1);
	cin>>m;
	for(int i=1;i<=m;i++)
	{
		cin>>s>>t>>ox>>oy>>r;
		if(!ox&&!oy)
		{
			if(s==t)cout<<1<<'\n';
			else cout<<0<<'\n';
		}
		else if(!ox||!oy)
		{
			cout<<1<<'\n';
		}
		else
		{
			int lca=LCA(s,t);
			int dis=dep[s]-dep[lca]+dep[t]-dep[lca]+1;
			cout<<dis<<'\n';
		}
	}
	return;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	if(c==1)
	{
		solve1();
		return 0;
	}
	int x,y;
	for(int i=1;i<n;i++)
	{
		cin>>x>>y;
		edge[x].push_back(y);
		edge[y].push_back(x);
	}
	if(c==2)
	{
		solve2();
		return 0;
	}
	cin>>m;
	for(int i=1;i<=m;i++)
	{
		cin>>s>>t>>ox>>oy>>r;
	}
	return 0;
}