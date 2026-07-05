#include<bits/stdc++.h>
#define int long long
#define mod 998244353
using namespace std;
int fpow(int x,int y)
{
	int ans=1,l=x;
	while(y)
	{
		if(y&1) ans=ans*l%mod;
		l=l*l%mod;
		y>>=1;
	}
	return ans;
}
vector<int> e[5005];
int f[5005][5005],xl[5005],siz[5005];
int g1[5005][5005],g2[5005][5005],p[5005];
int inv[10005],ans;
void dfs(int x,int fa)
{
	siz[x]=1;
	for(int u:e[x])
	{
		if(u==fa) continue;
		dfs(u,x);
		siz[x]+=siz[u];
	}
	int s=0,w=0;
	g1[0][0]=1;
	for(int u:e[x])
	{
		if(u==fa) continue;
		s++;
		for(int j=0;j<=siz[u]+w;j++) g1[s][j]=0;
		for(int j=1;j<=siz[u];j++)
		{
			for(int k=0;k<=w;k++)
			{
				(g1[s][j+k]+=g1[s-1][k]*f[u][j]%mod)%=mod;
			}
		}
		w+=siz[u];
	}
	w=0,g2[s+1][0]=1;
	for(int i=e[x].size()-1;i>=0;i--)
	{
		int u=e[x][i];
		if(u==fa) continue;
		for(int j=0;j<=siz[u]+w;j++) g2[s][j]=0;
		for(int j=1;j<=siz[u];j++)
		{
			for(int k=0;k<=w;k++)
			{
				(g2[s][j+k]+=g2[s+1][k]*f[u][j]%mod)%=mod;
			}
		}
		w+=siz[u],s--;
	}
	w=0;
	for(int u:e[x])//Çóxl
	{
		if(u==fa) continue;
		s++;
		for(int j=0;j<=siz[x];j++) p[j]=0;
		for(int j=0;j<=w;j++)
		{
			for(int k=0;k<=siz[x]-1-w-siz[u];k++)
			{
				(p[j+k]+=g1[s-1][j]*g2[s+1][k])%=mod;
			}
		}
		for(int j=1;j<=siz[u];j++)
		{
			for(int k=0;k<=siz[x]-siz[u]-1;k++)
			{
				(xl[u]+=f[u][j]*p[k]%mod*k%mod*inv[j+k]%mod)%=mod;
			}
		}
		ans=(ans+xl[u]*siz[u]%mod)%mod;
		for(int j=1;j<=siz[u];j++)
		{
			(f[x][j+1]+=f[u][j]*((1-xl[u]+mod)%mod)%mod)%=mod;
		}
		w+=siz[u];
	}
	if(e[x].size()==1&&fa) f[x][1]=1;
}
void solve()
{
	ans=0;
	int n; 
	scanf("%lld",&n);
	for(int i=1;i<=n;i++) e[i].clear();
	memset(f,0,sizeof(f)),memset(xl,0,sizeof(xl));
	for(int i=1;i<n;i++)
	{
		int x,y;
		scanf("%lld%lld",&x,&y);
		e[x].push_back(y);
		e[y].push_back(x);
	}
	dfs(1,0);
	printf("%lld\n",ans);
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=10000;i++) inv[i]=fpow(i,mod-2);
	int c,t;
	scanf("%lld%lld",&c,&t);
	while(t--) solve();
}
