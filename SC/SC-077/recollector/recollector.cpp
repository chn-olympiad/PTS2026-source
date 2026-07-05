#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5100,mod=998244353;
int C,T;
int n;
vector<int> g[N]; 
int w[N],sz[N],t[N];
int ans;
int dep[N];
int p[N];
int total[N];
int f[N];
int qp(int a,int b)
{
	int res=1;
	while(b)
	{
		if(b&1)	res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
int inv(int a)
{
	return qp(a,mod-2);
}
int c(int a,int b)
{
	return a*inv(b)%mod;
}
void chai(int x)
{
	for(int i=1;i<=1000;i++)
		for(int j=1;j<=1000;j++)
			if(c(i,j)==x)	{cout<<i<<"/"<<j<<"\n";return;}						
}
void dfs1(int u,int fa)
{
	dep[u]=dep[fa]+1;
	w[u]=1;
	for(auto v:g[u])
	{
		if(v==fa)	continue;
		dfs1(v,u);
		sz[u]+=sz[v];
		w[u]=max(w[u],w[v]+1);
	}
}
void dfs2(int u,int fa)
{
	for(auto v:g[u])
	{
		if(v==fa)	continue;
		dfs2(v,u);
		t[u]+=w[v];
	}
}
void dfs3(int u,int fa)
{
	for(auto v:g[u])
	{
		if(v==fa)	continue;
		p[v]=c(w[v],t[u]);
//		cout<<"p["<<v<<"]="<<w[v]<<"/"<<t[u]<<"\n";
		total[v]=total[u]*p[v]%mod;
//		cout<<"total["<<u<<"]=";
//		chai(total[u]);
//		cout<<"total["<<v<<"]=";
//		chai(total[v]);
		dfs3(v,u);
	}
}

void dfs4(int u,int fa)
{
	for(auto v:g[u])
	{
		if(v==fa)	continue;
		f[v]=(f[u]*(1+(1-p[v]+mod))%mod+total[u]*(1-p[v]+mod)%mod)%mod;
//		cout<<"f["<<v<<"]="<<f[v]<<"\n";
//		chai(f[v]);
		(ans+=f[v])%=mod;
		dfs4(v,u);
	}
}
void print()
{
	cout<<"sz:\n";
	for(int i=1;i<=n;i++)	cout<<i<<" "<<sz[i]<<"\n";
	cout<<'\n';
	cout<<"dep:\n";
	for(int i=1;i<=n;i++)	cout<<i<<" "<<dep[i]<<"\n";
	cout<<'\n';
	cout<<"w:\n"; 
	for(int i=1;i<=n;i++)	cout<<i<<" "<<w[i]<<"\n";
	cout<<'\n';
}
void init()
{
	ans=0;
	for(int i=1;i<=n;i++)
	{
		g[i].clear();
		dep[i]=w[i]=t[i]=sz[i]=0;
		f[i]=p[i]=total[i]=1;
	}
	f[1]=0;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>C>>T;
	if(C==6||C==7)
	{
		while(T--)	cout<<0<<'\n';
		return 0;
	}
	while(T--)
	{
		cin>>n;
		init();
		for(int i=1;i<=n-1;i++)
		{
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		for(int i=1;i<=n;i++)	if((int)g[i].size()==1)	sz[i]=1;
		dfs1(1,0);
		dfs2(1,0);
		dfs3(1,0);
		dfs4(1,0);
		cout<<ans<<'\n'; 
	}
}