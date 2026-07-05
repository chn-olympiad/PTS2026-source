#include <bits/stdc++.h>
#define pb push_back
#define fr first
#define sc second
typedef long long ll;
typedef unsigned long long ull;
typedef double db;
typedef long double ldb;
using namespace std;

const int N=200005;
int testid,n,m;
vector<int>sd[N];

/*
	All ends. 
*/

int dep[N],fa[N][20];
void dfs(int u)
{
	dep[u]=dep[fa[u][0]]+1;
	for(int i=1;(1<<i)<dep[u];i++)
		fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int v:sd[u])
	{
		if(v==fa[u][0]) continue;
		fa[v][0]=u;
		dfs(v);
	}
}
int getlca(int u,int v)
{
	if(dep[u]<dep[v]) swap(u,v);
	for(int i=19;~i;i--)
		if(dep[u]-(1<<i)>=dep[v]) u=fa[u][i];
	if(u==v) return u;
	for(int i=19;~i;i--)
		if(fa[u][i]!=fa[v][i])
			u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	ios::sync_with_stdio(0);
	cin>>testid>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		sd[u].pb(v);
		sd[v].pb(u);
	}
	
	dfs(1);
	
	cin>>m;
	while(m--)
	{
		int s,t,o1,o2,r;
		cin>>s>>t>>o1>>o2>>r;
		
		int ans;
		if(o1==1 && o2==1) ans=dep[s]+dep[t]-2*dep[getlca(s,t)]+1;
		else if(o1==0 && o2==0) ans=0;
		else ans=1;
		cout<<ans<<'\n';
	}
	return 0;
}

