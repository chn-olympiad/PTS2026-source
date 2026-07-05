#include<cstdio>
#include<algorithm>
#define ll long long
using namespace std;
const int N=5005,mod=998244353;
int n,c,T,head[N],edgenum;
int dep[N],mx[N],siz[N],cnt,p[N];
ll inv[N],ans,f[N][N],g[N],f1[15][N],g1[N];
struct edge{
	int to,nxt;
}e[N*2];
inline void add_edge(int u,int v)
{
	e[++edgenum].nxt=head[u];
	e[edgenum].to=v;
	head[u]=edgenum;
}
inline void solve(int d,int u,int l,int r,int sum)
{
	if(l==r)
	{
		int v=p[l];
//		if(u==1) printf("%d %d %d\n",l,r,g[0]);
		for(int i=0;i<=sum;i++)
		{
			for(int j=1;j<=mx[v]-dep[v]+1;j++)
			{
				ll x=f[v][j]*g[i]%mod*inv[i+j]%mod*j%mod;
				ans=(ans-siz[v]*x)%mod;
				f[u][j+1]=(f[u][j+1]+x)%mod;
			}
		}
		return;
	}
	int mid=(l+r)>>1;
	for(int i=0;i<=sum;i++) f1[d][i]=g[i];
	int sum1=sum;
	for(int i=l;i<=mid;i++)
	{
		int v=p[i],x=mx[v]-dep[v]+1;
		for(int j=0;j<=sum1+x;j++) g1[j]=0;
		for(int j=1;j<=x;j++)
		{
			for(int k=0;k<=sum1;k++)
			{
				g1[j+k]=(g1[j+k]+g[k]*f[v][j])%mod;
			}
		}
		sum1+=x;
		for(int j=0;j<=sum1;j++) g[j]=g1[j];
	}
	solve(d+1,u,mid+1,r,sum1);
	for(int i=0;i<=sum1;i++) g[i]=f1[d][i];
	sum1=sum;
	for(int i=mid+1;i<=r;i++)
	{
		int v=p[i],x=mx[v]-dep[v]+1;
		for(int j=0;j<=sum1+x;j++) g1[j]=0;
		for(int j=1;j<=x;j++)
		{
			for(int k=0;k<=sum1;k++)
			{
				g1[j+k]=(g1[j+k]+g[k]*f[v][j])%mod;
			}
		}
		sum1+=x;
		for(int j=0;j<=sum1;j++) g[j]=g1[j];
	}
	solve(d+1,u,l,mid,sum1);
	for(int i=0;i<=sum1;i++) g[i]=f1[d][i],f1[d][i]=0;
}
inline void dfs(int u,int fa)
{
	dep[u]=dep[fa]+1,mx[u]=dep[u],siz[u]=1;
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].to;
		if(v==fa) continue;
		dfs(v,u);
		siz[u]+=siz[v],mx[u]=max(mx[u],mx[v]);
	}
	cnt=0;
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].to;
		if(v==fa) continue;
		p[++cnt]=v;
	}
	ans=(ans+dep[u]-1)%mod;
	if(!cnt)
	{
		f[u][1]=1;
		return;
	}
	g[0]=1;
	for(int i=1;i<=mx[u]-dep[u]+1;i++) f[u][i]=0;
	solve(1,u,1,cnt,0);
//	printf("%d %d\n",cnt,u);
//	for(int i=1;i<=mx[u]-dep[u]+1;i++) printf("%lld ",f[u][i]);
//	printf("\n");
}
inline ll qpow(ll x,int y)
{
	ll res=1;
	while(y)
	{
		if(y&1) res=res*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return res;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&T);
	inv[0]=1;
	for(int i=1;i<N;i++) inv[i]=qpow(i,mod-2);
	while(T--)
	{
		ans=0;
		scanf("%d",&n);
//		n=5000;
		for(int i=1;i<=n;i++) head[i]=0;
		edgenum=0;
		for(int i=1;i<n;i++)
		{
			int u,v;
			scanf("%d%d",&u,&v);
			add_edge(u,v);
			add_edge(v,u);
		}
		dfs(1,0);
		printf("%lld\n",(ans+mod)%mod);
	}
	return 0;
}
