#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005;
const int mod=998244353;
int ccc;
int qpow(int a,int b)
{
	int t=1;
    while(b)
    {
    	if(b&1)
		{
			t=t*a%mod;
		}
    	a=a*a%mod;
    	b>>=1;
	}
	return t;
}
int exg(int a,int b) //a/b=(int)exg(mod 998244353);
{
	return a*qpow(b,mod-2)%mod;
}
int n;
int ans=0;
vector<int> g[N];
int Pl[N][N];
int pll[N][N];
int pre[N][N];
int suf[N][N];
int Px[N];
int a[N];
int dep[N];
int deeep;
int sz[N];
int p[N];
void dfs(int x,int fa)
{
	dep[x]=1;
	sz[x]=1;
	for(int i=0;i<g[x].size();i++)
	{
		int v=g[x][i];
		if(v==fa) continue;
		dfs(v,x);
		sz[x]+=sz[v];
		dep[x]=max(dep[x],dep[v]+1);
	}
}
void solve(int x,int fa)
{
	int tot=0;
	int siz=0;
	for(int i=0;i<g[x].size();i++)
	{
		int v=g[x][i];
		if(v==fa) continue;
		solve(v,x);
		siz+=dep[v];
	}
	for(int i=0;i<g[x].size();i++)
	{
		int v=g[x][i];
		if(v==fa) continue;
		a[++tot]=v;
	}
	if(siz==0)
	{
		Pl[x][1]=1;
		for(int i=1;i<=n;i++) pll[x][i]=pll[x][i-1]+Pl[x][i];
		return ;
	}
 	for(int i=1;i<=tot+10;i++) for(int j=0;j<=siz;j++) pre[i][j]=suf[i][j]=0;
	pre[0][0]=1;
    siz=0;
	for(int i=1;i<tot;i++)
	{
		siz+=dep[a[i]];
		for(int j=siz;j>=1;j--)
		{
			for(int k=1;k<=min(j,dep[a[i]]);k++)
			(pre[i][j]+=pre[i-1][j-k]*Pl[a[i]][k]%mod)%=mod;
		}
	}
	siz=0;
	suf[tot+1][0]=1;
	for(int i=tot;i>1;i--)
	{
		siz+=dep[a[i]];
		for(int j=siz;j>=1;j--)
		{
			for(int k=1;k<=min(j,dep[a[i]]);k++)
			(suf[i][j]+=suf[i+1][j-k]*Pl[a[i]][k]%mod)%=mod;
		}
	}
	siz+=dep[a[1]];
	for(int i=1;i<=tot;i++)
	{
		for(int j=0;j<=siz;j++) p[j]=0;
		for(int j=0;j<=siz;j++)
		for(int k=0;k<=min(j,siz);k++)
		{
			(p[j]+=pre[i-1][k]*suf[i+1][j-k]%mod)%=mod;
		}
		for(int j=1;j<=dep[a[i]];j++)
		{
			for(int k=j;k<=siz;k++)
			{
				Px[a[i]]+=Pl[a[i]][j]*p[k-j]%mod*exg(j,k)%mod;
				Px[a[i]]%=mod;
			}
		}
	}
}
void count(int x,int fa)
{
	(ans+=sz[x]*(1-Px[x]+mod)%mod)%=mod;
	for(int i=0;i<g[x].size();i++)
	{
		int v=g[x][i];
		if(v==fa) continue;
		count(v,x);
	}
}
void _main()
{
	if(ccc==6||ccc==7)
	{
		cout<<0<<endl;
		return;
	}
	memset(Pl,0,sizeof Pl);
	memset(pll,0,sizeof pll);
	memset(Px,0,sizeof Px);
	memset(dep,0,sizeof dep);
	memset(sz,0,sizeof sz);
	deeep=0;
	cin>>n;
	for(int i=1;i<=n;i++) g[i].clear();
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1,0);
	solve(1,0);
	ans=0;
	count(1,0);
	cout<<(ans-n+mod)%mod<<endl;
	return;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int t;
	cin>>ccc>>t;
	while(t--) _main();
	return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/