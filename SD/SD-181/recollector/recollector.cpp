#include<bits/stdc++.h>
#define int long long
//#define cerr cerr<<"error: "
using namespace std;
const int N=5e3+10,MOD=998244353;
int ksm(int a,int b){int res=1;for(;b;b>>=1,a=1ll*a*a%MOD)if(b&1) res=1ll*res*a%MOD;return res;}
int n;
vector<int> G[N];
int son[N];
int fa[N]; 
/*
int n;
vector<int> G[N];
int f[N][N];
int g[N];
int h[N];
int p[N];
int dep[N];
int siz[N];
void dfs2(int u,int fa)
{
	siz[u]=1;
	if(G[u].size()==1&&fa) dep[u]=1;
	for(auto v:G[u])
	{
		if(v==fa) continue;
		dfs2(v,u);
		dep[u]=max(dep[u],dep[v]+1);
		siz[u]+=siz[v]; 
	}
}
void dfs1(int u,int fa)
{
//	int sum=0;
	g[0]=1;
	if(G[u].size()==1&&fa) f[u][1]=1;
	for(auto v:G[u])
	{
		if(v==fa) continue;
		dfs1(v,u);
//		for(int i=0;i<=sum;i++) h[i]=g[i],g[i]=0;
//		for(int l=0;l<=dep[v];l++)
//			for(int i=0;i<=sum;i++)
//			{
//				g[i+l]=(g[i+l]+h[i]*f[v][l]%MOD)%MOD;
////				cerr<<h[i]<<" "<<f[v][l]<<endl;
//			}
//		sum+=dep[v]; 
	}
	for(auto v:G[u])
	{
		if(v==fa) continue;
		g[0]=1;
		for(int i=0;i<=n;i++) g[i]=0;
		int sum=0;
		for(auto V:G[u])
		{
			if(V==fa||V==v) continue;
			dfs1(v,u);
			for(int i=0;i<=sum+dep[V];i++) h[i]=g[i],g[i]=0;
			for(int l=0;l<=dep[V];l++)
				for(int i=0;i<=sum;i++)
				{
					g[i+l]=(g[i+l]+h[i]*f[V][l]%MOD)%MOD;
				}
			sum+=dep[V]; 
		}
		for(int i=0;i<=sum;i++) h[i]=g[i];
//		for(int l=0;l<=dep[v];l++)
//			for(int i=0;i<=sum;i++)
//				h[i+l]=(h[i+l]-g[i]*f[v][l]%MOD+MOD)%MOD;
		for(int l=0;l<=dep[v];l++)
		{
			for(int i=0;i<=sum;i++)
			{
				f[u][l+1]=(f[u][l+1]+h[i]*f[v][l]%MOD*l%MOD*ksm(i+l,MOD-2)%MOD)%MOD;
				p[v]=(p[v]+h[i]*f[v][l]%MOD*l%MOD*ksm(i+l,MOD-2)%MOD)%MOD;
//				cerr<<h[i]<<" "<<f[v][l]<<" "<<l<<" "<<i+l<<endl;
			}
		}
	}
}
*/ 
void dfs1(int u)
{
	for(auto v:G[u])
	{
		if(v==fa[u]) continue;
		fa[v]=u;
		dfs1(v);
	}
}
int len[N];
int ans1,ans;
int res;
void dfs3(int u,int cnt)
{
	len[u]=1; 
	res+=cnt;
	int sum=0;
	bool f=false;
	for(auto v:G[u])
	{
		if(v==fa[u]) continue;
		if(v==son[u]) dfs3(v,cnt),len[u]=len[v]+1;
		else dfs3(v,cnt+1);
		sum+=len[v];
		f=true;
	}
	if(f) ans1=ans1*len[son[u]]%MOD*ksm(sum,MOD-2)%MOD;
} 
void dfs2(int x)
{
	if(x==n+1)
	{
		for(int i=1;i<=n;i++) len[i]=0;
		res=0,ans1=1;
		dfs3(1,0);
//		cerr<<res<<" "<<ans1<<endl;
		ans=(ans+res*ans1%MOD)%MOD;
		return ;
	}
	bool f=true;
	for(auto v:G[x])
	{
		if(v==fa[x]) continue;
		f=false;
		son[x]=v;
		dfs2(x+1); 
		son[x]=0;
	}
	if(f) dfs2(x+1);
} 
void cute_fzj_kuai_ruarua()
{
	ans=0;
	cin>>n;
	for(int i=1;i<=n;i++) G[i].clear(),fa[i]=0,son[i]=0,len[i]=0;
	bool f=true;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		if(u!=i||v!=i+1) f=false;
		G[u].push_back(v);
		G[v].push_back(u); 
	}
	if(f)
	{
		cout<<0<<endl;
		return ; 
	}
	dfs1(1);
	dfs2(1);
	cout<<ans<<endl;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--) cute_fzj_kuai_ruarua();
	return 0;
}
//freopen("recall.in","r",stdin);
//freopen("recall.our","w",stdout);

//罚坐3小时调试DP方程，拼尽全力无法战胜 
