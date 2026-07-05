#include<bits/stdc++.h>
using namespace std;
int csd,n,m,d[100010],f[100010][30];
vector<int> v[100010];
void dfs(int x,int y)
{
	d[x]=d[y]+1;
	f[x][0]=y;
	for(int i:v[x])
	{
		if(i==y) continue;
		dfs(i,x);
	}
}
int lca(int x,int y)
{
	if(d[x]<d[y]) swap(x,y);
	for(int i=20;i>=0;i--) if(d[f[x][i]]>=d[y]) x=f[x][i];
	if(x==y) return x;
	for(int i=20;i>=0;i--) if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
	return f[x][0];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>csd>>n;
	for(int i=1,x,y;i<n;i++)
	{
		cin>>x>>y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	dfs(1,0);
	for(int j=1;j<=20;j++)
	{
		for(int i=1;i<=n;i++)
		{
			f[i][j]=f[f[i][j-1]][j-1];
		}
	}
	cin>>m;
	for(int i=1,s,t,ox,oy,r;i<=m;i++)
	{
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0 && oy==0)
		{
			if(s==t) cout<<1<<"\n";
			else cout<<0<<"\n";
		}
		if(ox==1 && oy==0)
		{
			cout<<1<<"\n";
		}
		if(ox==0 && oy==1)
		{
			cout<<1<<"\n";
		}
		if(ox==1 && oy==1)
		{
			cout<<d[s]+d[t]-2*d[lca(s,t)]+1<<"\n";
		}
	}
	return 0;
}
