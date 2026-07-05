#include<bits/stdc++.h>
using namespace std;
const int P=998244353,N=5005;
int T,n,dp[N][N],inv[N],h[N],ans,sz[N];
vector<int>G[N];
int calcinv(int x)
{
	return x==1? 1:1LL*(P-P/x)*calcinv(P%x)%P;
}
void Inc(int&x,int y)
{
	(x+=y)>=P? x-=P:0;
}
void Dec(int&x,int y)
{
	(x-=y)<0? x+=P:0;
}
void dfs(int x,int y)
{
	int fl=0;
	h[x]=1,sz[x]=1;
	for(int v:G[x])
	{
		if(v==y)
			continue;
		dfs(v,x),fl=1,h[x]=max(h[x],h[v]+1),sz[x]+=sz[v];
	}
	if(y)
		Inc(ans,sz[x]);
	if(!fl)
	{
		dp[x][1]=1;
		return;
	}
	static int f[N],g[N];
	int nw=0;
	memset(f,0,sizeof(f));
	f[0]=1;
	for(int v:G[x])
	{
		if(v==y)
			continue;
		memset(g,0,sizeof(g));
		for(int i=1;i<=h[v];i++)
			for(int j=0;j<=nw;j++)
				Inc(g[i+j],1LL*f[j]*dp[v][i]%P);
		memcpy(f,g,sizeof(f));
		nw+=h[v];
	}
	for(int v:G[x])
	{
		if(v==y)
			continue;
		memset(g,0,sizeof(g));
		int z=1;
		while(!dp[v][z]&&z<=h[v])
			++z;
		if(z>h[v])
			continue;
		int k=calcinv(dp[v][z]);
		memcpy(g,f,sizeof(g));
		for(int i=0;i<=nw-h[v];i++)
		{
			assert(!g[i]);
			g[i]=1LL*g[i+z]*k%P;
			for(int j=z;j<=h[v];j++)
				Dec(g[i+j],1LL*dp[v][j]*g[i]%P);
		}
		int s=0;
		for(int i=0;i<=nw-h[v];i++)
		{
			for(int j=1;j<=h[v];j++)
			{
				int w=1LL*g[i]*dp[v][j]%P*inv[i+j]%P*j%P;
				Inc(s,w);
				Inc(dp[x][j+1],w);
			}
		}
		Dec(ans,1LL*s*sz[v]%P);
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[1]=1;
	for(int i=2;i<N;i++)
		inv[i]=1LL*(P-P/i)*inv[P%i]%P;
	scanf("%*d%d",&T);
	while(T--)
	{
		memset(dp,0,sizeof(dp)),ans=0;
		scanf("%d",&n);
		for(int i=1,u,v;i<n;i++)
			scanf("%d%d",&u,&v),G[u].push_back(v),G[v].push_back(u);
		dfs(1,0);
		for(int i=1;i<=n;i++)
			G[i].clear();
		printf("%d\n",ans);
	}
}
