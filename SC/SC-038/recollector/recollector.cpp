#include <bits/stdc++.h>
using namespace std;
const int MAXN=5010,mod=998244353;
int c,T,n,f[MAXN][MAXN],head[MAXN],k,ans,in[MAXN];
int sz[MAXN],dep[MAXN],mnd[MAXN],g[MAXN],h[MAXN][MAXN];
struct edge{
	int v,nxt;
}e[MAXN<<1];
void adde(int u,int v)
{
	e[++k]={v,head[u]},head[u]=k;
	e[++k]={u,head[v]},head[v]=k;
}
int inv(int x)
{
	int y=mod-2,ans=1;
	while(y)
	{
		if(y&1) ans=1ll*ans*x%mod;
		x=1ll*x*x%mod,y>>=1;
	}
	return ans;
}
void dfs(int u,int fa)
{
	int l=0,r=0;
	sz[u]=dep[u]=1,mnd[u]=n+1;
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].v;
		if(v!=fa)
		{
			dfs(v,u);
			l+=mnd[v],r+=dep[v];
			sz[u]+=sz[v],dep[u]=max(dep[u],dep[v]+1),mnd[u]=min(mnd[u],mnd[v]+1);
		}
	}
	if(u!=1) ans+=sz[u];
	for(int i=mnd[u];i<=dep[u];i++) f[u][i]=0;
	if(mnd[u]==n+1) mnd[u]=1,f[u][1]=1;
	g[0]=1;
	for(int i=1;i<=r;i++) g[i]=0;
	l=r=0;
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].v;
		if(v!=fa)
		{
			for(int j=r;j>=l;j--)
			{
				for(int k=mnd[v];k<=dep[v];k++)
				{
					g[j+k]=(g[j+k]+1ll*g[j]*f[v][k])%mod;
				}
				g[j]=0;
			}
			l+=mnd[v],r+=dep[v];
		}
	}
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].v;
		if(v!=fa)
		{
			l-=mnd[v],r-=dep[v];
			for(int j=l;j<=r;j++)
			{
				h[v][j]=1ll*g[j+mnd[v]]*inv(f[v][mnd[v]])%mod;
				for(int k=mnd[v];k<=dep[v];k++)
				{
					g[j+k]=(g[j+k]-1ll*h[v][j]*f[v][k]%mod+mod)%mod;
				}
			}
			for(int j=r;j>=l;j--)
			{
				for(int k=mnd[v];k<=dep[v];k++)
				{
					g[j+k]=(g[j+k]+1ll*h[v][j]*f[v][k])%mod;
				}
			}
			l+=mnd[v],r+=dep[v];
		}
	}
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].v;
		if(v!=fa)
		{
			l-=mnd[v],r-=dep[v];
			for(int j=mnd[v];j<=dep[v];j++)
			{
				for(int k=l;k<=r;k++)
				{
					int p=1ll*f[v][j]*h[v][k]%mod*j%mod*in[k+j]%mod;
					ans=(ans-1ll*sz[v]*p%mod+mod)%mod;
					f[u][j+1]=(f[u][j+1]+p)%mod;
				}
			}
			l+=mnd[v],r+=dep[v];
		}
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	in[1]=1;
	for(int i=2;i<=5000;i++) in[i]=1ll*(mod-mod/i)*in[mod%i]%mod;
	while(T--)
	{
		cin>>n;k=ans=0;
		for(int i=1;i<=n;i++) head[i]=0;
		for(int i=1;i<=n;i++) for(int j=0;j<=n;j++) h[i][j]=0;
		for(int i=1,u,v;i<n;i++) cin>>u>>v,adde(u,v);
		dfs(1,0);
		cout<<ans<<endl;
	}
}