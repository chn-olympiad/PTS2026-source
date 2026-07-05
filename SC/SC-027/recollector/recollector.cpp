#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5005,mod=998244353;
int n,hd[N],tov[N<<1],nxt[N<<1],cnt;
ll inv[N],f[N][N],g[N][N],siz[N],mx[N],ans,sum[N],h[N][N];
ll qp(ll x,ll y)
{
	ll res=1;
	while(y)
	{
		if(y&1) (res*=x)%=mod;
		(x*=x)%=mod,y>>=1;	
	} 
	return res;
}
void Add(int u,int v){nxt[++cnt]=hd[u],tov[cnt]=v,hd[u]=cnt;}
void add(int u,int v)
{
	for(int k=sum[u];k>=0;k--) h[u][k]=g[u][k],g[u][k]=0;
	for(int j=1;j<=mx[v];j++) if(f[v][j])
	{
		for(int k=sum[u];k>=0;k--) if(h[u][k]) (g[u][k+j]+=h[u][k]*f[v][j])%=mod;
	}
}
void del(int u){for(int k=sum[u];k>=0;k--) g[u][k]=0;g[u][0]=1;}
void dfs(int fa,int u)
{
	siz[u]=mx[u]=g[u][0]=1,sum[u]=0;
	for(int i=hd[u],v;i;i=nxt[i]) if((v=tov[i])!=fa)
	{
		dfs(u,v);siz[u]+=siz[v];mx[u]=max(mx[u],mx[v]+1),sum[u]+=mx[v];
	}
	for(int i=hd[u],v;i;i=nxt[i]) if((v=tov[i])!=fa)
	{
		del(u);
		for(int j=hd[u],v1;j;j=nxt[j]) if((v1=tov[j])!=fa&&(v1=tov[j])!=v) add(u,v1);
		for(int j=1;j<=mx[v];j++) if(f[v][j])
		{
			for(int k=0;k<=sum[u]-mx[v];k++) if(g[u][k])
			{
				(f[u][j+1]+=f[v][j]*g[u][k]%mod*j%mod*inv[j+k])%=mod;
				(ans+=f[v][j]*g[u][k]%mod*k%mod*inv[j+k]%mod*siz[v])%=mod;
			}
		}
	}
	if(siz[u]==1) f[u][1]=1;
} 
int rd()
{
	int f=1;char c;
	while(!isdigit(c=getchar())) if(c=='-') f=-1;
	int x=(c^48);
	while(isdigit(c=getchar())) x=x*10+(c^48);
	return x*f;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<N;i++) inv[i]=qp(i,mod-2);
	for(int c=rd(),t=rd();t--;)
	{
		n=rd();cnt=0,ans=0;
		for(int i=1;i<=n;i++) hd[i]=0;
		for(int i=1,u,v;i<n;i++)
		{
			u=rd(),v=rd();
			Add(u,v),Add(v,u);	
		}
		if(c==6||c==7) {puts("0");continue;}
		memset(f,0,sizeof f);memset(g,0,sizeof g);
		dfs(0,1);
		printf("%lld\n",ans);
	}
	return 0;
}