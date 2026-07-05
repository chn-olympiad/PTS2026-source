//SN-0002 lishujia xiantieyizhongguojihezuoxuexiao
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e3+5,Mod=998244353;
int C,T,n,d[N],inv[N],ans,f[N][N],g[N],s[N],son[N],w[N],siz[N];
vector<int>v[N];
int ksm(int x,int y)
{
	int ret=1,bace=x;
	while(y)
	{
		if(y&1)ret=ret*bace%Mod;
		bace=bace*bace%Mod;
		y>>=1;
	}
	return ret;
}
void init()
{
	for(int i=1;i<=5e3;i++)inv[i]=ksm(i,Mod-2);
}
void dfs(int x,int fa)
{
	int sum=0,tot=0;
	d[x]=1,siz[x]=1;
	for(auto y:v[x])
		if(y^fa)
		{
			dfs(y,x),d[x]=max(d[x],d[y]+1),tot+=w[y],siz[x]+=siz[y];
			if(w[y]>d[y])
			{
				w[x]=1e9;
				return;
			}
			if(d[y]-w[y]>d[son[x]]-w[son[x]])son[x]=y;
		}
	if(!son[x])
	{
		f[x][0]=1,w[x]=1;
		return;
	}
	memset(g,0,sizeof(g));
	g[0]=1,sum=0;
	for(auto y:v[x])
		if(y!=fa&&y!=son[x])
		{
			for(int i=sum;~i;i--)
			{
				for(int j=1;j<=d[y]-w[y];j++)g[i+j]=(g[i+j]+g[i]*f[y][j])%Mod;
				g[i]=g[i]*f[y][0]%Mod;
			}
			sum+=d[y]-w[y];
		}
	int W=0;
	for(int i=0;i<=d[son[x]]-w[son[x]];i++)
		for(int j=0;j<=sum;j++)
		{
			int tmp=(i+w[son[x]])*inv[i+j+tot]%Mod*f[son[x]][i]%Mod*g[j]%Mod;
			f[x][i+w[son[x]]+1]+=tmp,W+=tmp;
			if(f[x][i+w[son[x]]+1]>=Mod)f[x][i+w[son[x]]+1]-=Mod;
			if(W>=Mod)W-=Mod;
		}
	ans=(ans+siz[son[x]]*(1-W+Mod))%Mod;
	for(int i=sum;~i;i--)
	{
		for(int j=1;j<=d[son[x]]-w[son[x]];j++)g[i+j]=(g[i+j]+g[i]*f[son[x]][j])%Mod;
		g[i]=g[i]*f[son[x]][0]%Mod;
	}
	sum+=d[son[x]]-w[son[x]];
	for(int i=0;i<=sum;i++)s[i]=g[i];
	for(auto y:v[x])
		if(y!=fa&&y!=son[x])
		{
			int INV=ksm(f[y][0],Mod-2),len=d[y]-w[y],W=0;
			for(int i=0;i<=sum-len;i++)
			{
				g[i]=g[i]*INV%Mod;
				for(int j=1;j<=len;j++)
				{
					g[i+j]-=g[i]*f[y][j]%Mod;
					if(g[i+j]<0)g[i+j]+=Mod;
				}
			}
			for(int i=0;i<=sum-len;i++)
				for(int j=0;j<=len;j++)
				{
					int tmp=(j+w[y])*inv[i+tot+j]%Mod*g[i]%Mod*f[y][j]%Mod;
					f[x][j+w[y]+1]+=tmp,W+=tmp;
					if(f[x][j+w[y]+1]>=Mod)f[x][j+w[y]+1]-=Mod;
					if(W>=Mod)W-=Mod;
				}
			for(int i=0;i<=sum;i++)g[i]=s[i];
			ans=(ans+siz[y]*(1-W+Mod))%Mod;
		}
	while(w[x]<=d[x]&&!f[x][w[x]])w[x]++;
	for(int i=w[x];i<=d[x];i++)f[x][i-w[x]]=f[x][i];
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	d[0]=-1e9;
	init();
	scanf("%lld%lld",&C,&T);
	while(T--)
	{
		ans=0;
		memset(f,0,sizeof(f)),memset(son,0,sizeof(son)),memset(w,0,sizeof(w));
		scanf("%lld",&n);
		for(int i=1;i<=n;i++)v[i].clear();
		for(int i=1;i<n;i++)
		{
			int x,y;
			scanf("%lld%lld",&x,&y);
			v[x].push_back(y),v[y].push_back(x);
		}
		dfs(1,0);
		printf("%lld\n",ans);
	}
	return 0;
}

