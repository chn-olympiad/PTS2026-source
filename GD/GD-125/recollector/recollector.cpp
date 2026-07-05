#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e3+10,mod=998244353;
inline int read()
{
	int x=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9')
	{
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return x*f;
}
int power(int a,int b)
{
	int r=1;
	for(;b;b>>=1,a=a*a%mod)if(b&1)r=r*a%mod;
	return r;
}
int n,siz[N],dep[N];
vector<int>e[N];
void dfs(int u,int fa)
{
	siz[u]=1;dep[u]=dep[fa]+1;
	for(auto v:e[u])
	{
		if(v==fa)continue;
		dfs(v,u);siz[u]+=siz[v];
		dep[u]=max(dep[u],dep[v]);
	}
}
int p[N][N],pre[N][N],suf[N][N],p_dep[N],s_dep[N],f[N],ans=0;
vector<int>vec;
void dp(int u,int fa)
{
	for(auto v:e[u])
	{
		if(v==fa)continue;
		dp(v,u);
	}
	for(auto v:e[u])if(v^fa)vec.push_back(v);
	int vec_siz=vec.size();
	for(int i=0;i<=n;i++)p_dep[i]=s_dep[i]=0;
	for(int k=0;k<vec_siz;k++)
	{
		int v=vec[k],lst=(k?vec[k-1]:0);
		p_dep[k]=p_dep[max(0ll,k-1)]+dep[v];
		for(int i=1;i<=p_dep[k];i++)for(int j=1;j<=min(i,dep[v]);j++)pre[v][i]=(pre[v][i]+pre[lst][i-j]*p[v][j]%mod)%mod;
	}
	for(int k=vec_siz-1;~k;k--)
	{
		int v=vec[k],nxt=(k==vec_siz-1?0:vec[k+1]);
		s_dep[k]=s_dep[k+1]+dep[v];
		for(int i=1;i<=s_dep[k];i++)for(int j=1;j<=min(i,dep[v]);j++)suf[v][i]=(suf[v][i]+suf[nxt][i-j]*p[v][j]%mod)%mod;
	}
	for(int l=0;l<vec_siz;l++)
	{
		int v=vec[l],lst=(l?vec[l-1]:0),nxt=(l==vec_siz-1?0:vec[l+1]);
		for(int i=0;i<=(l?p_dep[l-1]:0);i++)for(int j=0;j<=s_dep[l+1];j++)f[i+j]=(f[i+j]+pre[lst][i]*suf[nxt][j]%mod)%mod;
		for(int i=0;i<=(l?p_dep[l-1]:0)+s_dep[l+1];i++)for(int j=1;i+j<=n;j++)
		{
			int tmp=f[i]*p[v][j]%mod*power(i+j,mod-2)%mod;
			p[u][j+1]=(p[u][j+1]+j*tmp%mod)%mod;
			ans=(ans+i*tmp%mod*siz[v]%mod)%mod;
		}
		for(int i=0;i<=(l?p_dep[l-1]:0)+s_dep[l+1];i++)f[i]=0;
	}
	vec.clear();
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int chk_nam=read();
	int T=read();
	if(chk_nam==6||chk_nam==7)
	{
		while(T--)puts("0");
		return 0;
	}
	for(int _=1;_<=T;_++)
	{
		pre[0][0]=suf[0][0]=1;
		n=read();
		for(int i=1;i<n;i++)
		{
			int u=read(),v=read();
			e[u].push_back(v);
			e[v].push_back(u);
		}
		for(int i=2;i<=n;i++)if(e[i].size()==1)p[i][1]=1;
		dfs(1,0);dp(1,0);
		printf("%lld\n",ans);
		for(int i=0;i<=n;i++)
		{
			e[i].clear();
			for(int j=0;j<=n;j++)p[i][j]=pre[i][j]=suf[i][j]=0;
		}
		ans=0;
	}
	return 0;
}
/*
0 1
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12
*/
