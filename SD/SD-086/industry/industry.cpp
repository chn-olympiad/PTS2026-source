#include<iostream>
#include<vector>
#include<cstdio>
using namespace std;
const int N = 1e5+8;
const int L = 20;
int c,n,m,pa[N][L],dep[N];
vector<int>adj[N];
void dfs(int u,int f)
{
	pa[u][0] = f,dep[u] = dep[f]+1;
	for(int i = 1;i < L;i++)pa[u][i] = pa[pa[u][i-1]][i-1];
	for(int v:adj[u])if(v != f)dfs(v,u);
}
int lca(int u,int v)
{
	if(u == v)return u;
	if(dep[u] > dep[v])swap(u,v);
	for(int i = L-1;i >= 0;i--)if(dep[pa[v][i]] >= dep[u])v = pa[v][i];
	if(u == v)return u;
	for(int i = L-1;i >= 0;i--)if(pa[u][i] != pa[v][i])u = pa[u][i],v = pa[v][i];
	return pa[u][0];
}
int dist(int u,int v){return dep[u]+dep[v]-2*dep[lca(u,v)];}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i = 1,u,v;i < n;i++)cin>>u>>v,adj[u].push_back(v),adj[v].push_back(u);
	cin>>m;
	dfs(1,0);
	for(int i = 1,s,t,ox,oy,r;i <= m;i++){
		cin>>s>>t>>ox>>oy>>r;
		if(r == 1)
		{
			if(ox == 0&&oy == 0&&s != t)cout<<0<<"\n";
			else if(ox == 0||oy == 0)cout<<1<<"\n";
			else cout<<dist(s,t)+1<<"\n";
		}
	}
	return 0;
}
