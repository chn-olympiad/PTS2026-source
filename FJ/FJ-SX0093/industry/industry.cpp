#include<bits/stdc++.h>
using namespace std;
int c,n,m,s,t,x,y,r,siz[100050],f[100050];
vector<int> g[100050];
void dfs(int u,int v)
{
	siz[u]=1;
	for(auto vv:g[u])
	{
		f[vv]=u;
		if(vv==v)continue;
		dfs(vv,u);
		siz[u]+=siz[vv];
	}
}
int quary(int a,int b)
{
	dfs(a,-1);
	int rk=1;
	for(int i=1;i<=n;i++)
	{
		if(siz[i]>siz[t])rk++;
	}
	if(rk<=r)return 1;
	else return 0;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	for(int i=1;i<=n-1;i++)
	{
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin>>m;
	while(m--)
	{
		cin>>s>>t>>x>>y>>r;
		cout<<quary(s,t)<<endl;
	}
}
