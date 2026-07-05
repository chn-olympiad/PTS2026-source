#include<bits/stdc++.h>
#define ll long long
#define pb emplace_back
#define ull unsigned ll
using namespace std;
const int mod=998244353;
const int N=5005;
int n;
vector<int>E[N];
ll f[N][N];
ll g[N],T[N],G[N];
int L[N];
int siz[N];
ll inv[N];
ll res;
int C;
ll h[N][N];int S[N];
ll w[N];
void Bag(ll *g,int v,int sum)
{
	for(int i=0;i<=sum+L[v];i++) T[i]=g[i],g[i]=0;
	
	for(int i=0;i<=sum;i++)
		for(int j=1;j<=L[v];j++)
			g[i+j]=(g[i+j]+T[i]*f[v][j])%mod;
}
void dfs(int u,int fa)
{
	w[u]=0;
	int sum=0;
	for(int &v:E[u])
	{
		if(v==fa)
		{
			v=E[u].back();
			E[u].pop_back();
			break;
		}
	}
	for(int v:E[u])
		dfs(v,u);
	L[u]=1;
	siz[u]=1;
	h[0][0]=1;G[0]=1;
	for(int i=1;i<=E[u].size();i++)
	{
		int v=E[u][i-1];
		
		for(int j=0;j<=S[i-1]+L[v];j++) h[i][j]=h[i-1][j];
		
		Bag(h[i],v,S[i-1]);
		S[i]=S[i-1]+L[v];
		L[u]=max(L[u],L[v]+1);
		siz[u]+=siz[v];
	}
	for(int i=0;i<=L[u];i++) f[u][i]=0;
	
	for(int k=E[u].size();k>=1;k--)
	{
		int v=E[u][k-1];
		if(v==fa) continue;
		
		for(int i=0;i<=sum+S[k-1];i++) g[i]=0;
		for(int i=0;i<=sum;i++)
		{
			for(int j=0;j<=S[k-1];j++)
				g[i+j]=(g[i+j]+h[k-1][j]*G[i])%mod;
		}		
		
		for(int i=0;i<=sum+S[k-1];i++)//外面链长度 
		{
			for(int j=1;j<=L[v]+1;j++)//当前链长度
			{
				f[u][j]=(f[u][j]+f[v][j-1]*g[i]%mod*(j-1)%mod*inv[i+j-1])%mod;
				w[v]=(w[v]+f[v][j-1]*g[i]%mod*(j-1)%mod*inv[i+j-1])%mod;
			}
		}
		
		Bag(G,v,sum);
		sum+=L[v];
	}
	for(int i=0;i<=siz[u];i++) g[i]=G[i]=0;
	if(siz[u]==1) f[u][1]=1;
}
void mian()
{
	res=0;
	scanf("%d",&n);
	for(int i=1;i<n;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		E[u].pb(v),E[v].pb(u);
	}
	dfs(1,0);
	for(int i=2;i<=n;i++) 
		res=(res+(1+mod-w[i])*siz[i])%mod;
	for(int i=1;i<=n;i++) E[i].clear();
	printf("%lld\n",res);
}
void init(const int n)
{
	inv[1]=1;
	for(int i=2;i<=n;i++)
		inv[i]=(mod-mod/i)*inv[mod%i]%mod;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int T;
	scanf("%d%d",&C,&T);
	init(N-5);
	while(T--) mian();
	return 0;
}
