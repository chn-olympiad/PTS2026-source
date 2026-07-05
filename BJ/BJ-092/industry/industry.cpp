#include<bits/stdc++.h>
using namespace std;
#define int long long 
const int N=1e5+10;
vector<int> edge[N];
int f[N][21],h[N],g[N],lg[N],d[N],o1[N],o2[N];
map<vector<int>,int> mp;
vector<int> dp[N];
void dfs(int u,int fa)
{
	d[u]=d[fa]+1,f[u][0]=fa;
	for(int i=1;i<=20;i++) f[u][i]=f[f[u][i-1]][i-1];
	for(int v:edge[u])
	{
		if(v==fa) continue;
		dfs(v,u);
		g[u]=max(g[u],g[v]+1);
	}
	h[u]=g[u];
}
vector<int> solve(int u,int v)
{
	vector<int> res;
	while(u!=v)
	{
		if(d[u]<d[v]) swap(u,v);
		//~ cout<<u<<" "<<v<<" "<<d[u]<<" "<<d[v]<<endl;
		res.push_back(u),u=f[u][0];
	}
	res.push_back(u);
	return res;
}
int ff(int rt,int u,int v)
{
	if(u==v) return 1;
	if(u==rt) return 2;
	if(v==rt) return 2;
	return 3;
}
int lca(int u,int v)
{
	if(d[u]<d[v]) swap(u,v);
	while(d[u]>d[v]) u=f[u][lg[d[u]-d[v]]];
	if(u==v) return u;
	for(int i=20;i>=0;i--)
		if(f[u][i]!=f[v][i]) u=f[u][i],v=f[v][i];
	return f[u][0];
}
void gf(int u,int fa)
{
	if(edge[u].size()==1&&edge[u][0]==fa)
	{
		dp[u].push_back(0);
		return;
	}
	for(int v:edge[u])
	{
		if(v==fa) continue;
		gf(v,u);
	}
}
signed main()
{
	for(int i=2;i<N;i++) lg[i]=lg[i>>1]+1;
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int id,n,q;
	cin>>id>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	dfs(1,0);
	for(int i=2;i<=n;i++) h[i]=max(h[i],g[f[i][0]]+1);
	if(id==1)
	{
		int rt=0;
		for(int i=1;i<=n;i++)
			if(edge[i].size()==n-1) rt=i;
		cin>>q;
		while(q--)
		{
			int u,v,ox,oy,k,res=0;
			cin>>u>>v>>ox>>oy>>k;
			vector<int> a={u},b={v};
			if(ox) a=solve(u,v);
			if(oy) b=solve(u,v);
			for(int i:a)
				for(int j:b)
					if(ff(rt,i,j)<=k) res++;
			cout<<res<<'\n';
		}
		return 0;
	}
	if(id==2)
	{
		cin>>q;
		while(q--)
		{
			int u,v,ox,oy,k;
			cin>>u>>v>>ox>>oy>>k;
			if(ox==0&&oy==0)
			{
				if(u==v) cout<<1<<'\n';
				else cout<<0<<'\n';
			}
			else if(ox==0||oy==0) cout<<1<<'\n';
			else cout<<d[u]+d[v]-d[lca(u,v)]*2+1<<'\n';
		}
		return 0;
	}
	if(id==3||id==4)
	{
		cin>>q;
		while(q--)
		{
			int u,v,ox,oy,k;
			cin>>u>>v>>ox>>oy>>k;
			if(v==f[u][0]) cout<<1<<'\n';
			else cout<<0<<'\n';
		}
		return 0;
	}
	cin>>q;
	while(q--)
	{
		mp.clear();
		for(int i=1;i<=n;i++) dp[i].clear();
		int u,v,ox,oy,k;
		cin>>u>>v>>ox>>oy>>k;
		gf(1,0);
	}
	return 0;
}
