#include<bits/stdc++.h>
using namespace std;
#define int long long
int in()
{
	int k=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9')k=k*10+c-'0',c=getchar();
	return k*f;
}
void out(int x)
{
	if(x<0)putchar('-'),x=-x;
	if(x<10)putchar(x+'0');
	else out(x/10),putchar(x%10+'0');
}
const int N=5010,mod=998244353;
int ksm(int a,int b)
{
	int res=1;
	for(;b;a=a*a%mod,b>>=1)if(b&1)res=res*a%mod;
	return res;
}
int inv[N];
vector<int>e[N];
int fa[N],p[N],siz[N];
int f[N][N];
vector<int>b;
int g[N],y[N];
void solve(int l,int r,int n)
{
	if(l==r)
	{
		for(int i=0;i<=n;i++)for(int j=0;i+j<=n;j++)
			p[b[l]]=(p[b[l]]+j*inv[i+j]%mod*f[b[l]][j]%mod*g[i]%mod)%mod;
		return;
	}
	vector<int>tmp(n+1);
	for(int i=0;i<=n;i++)tmp[i]=g[i];
	int mid=(l+r)>>1;
	for(int x=mid+1;x<=r;x++)
	{
		for(int i=0;i<=n;i++)y[i]=0;
		for(int i=0;i<=n;i++)
			for(int j=0;i+j<=n;j++)y[i+j]=(y[i+j]+g[i]*f[b[x]][j]%mod)%mod;
		for(int i=0;i<=n;i++)g[i]=y[i];
	}
	solve(l,mid,n);
	for(int i=0;i<=n;i++)g[i]=tmp[i];
	for(int x=l;x<=mid;x++)
	{
		for(int i=0;i<=n;i++)y[i]=0;
		for(int i=0;i<=n;i++)
			for(int j=0;i+j<=n;j++)y[i+j]=(y[i+j]+g[i]*f[b[x]][j]%mod)%mod;
		for(int i=0;i<=n;i++)g[i]=y[i];
	}
	solve(mid+1,r,n);
}
void dp(int u,int ff)
{
	fa[u]=ff,siz[u]=1;
	for(int v:e[u])if(v!=ff)dp(v,u),siz[u]+=siz[v];
	if(siz[u]==1)return f[u][1]=1,void();
	b.clear(),g[0]=1;
	for(int i=1;i<=siz[u];i++)g[i]=0;
	for(int v:e[u])if(v!=ff)b.push_back(v);
	solve(0,b.size()-1,siz[u]);
	for(int v:e[u])
	{
		if(v==ff)continue;
		for(int i=0;i<=siz[v];i++)f[u][i+1]=(f[u][i+1]+f[v][i]*p[v]%mod)%mod;
//		cerr<<"choose "<<u<<"--"<<v<<" p = "<<p[v]<<"\n";
	}
//	for(int i=0;i<=siz[u];i++)cerr<<"node "<<u<<"  len = "<<i<<" p = "<<f[u][i]<<"\n";
}
void clear(int n)
{
	for(int i=0;i<=n;i++)e[i].clear(),fa[i]=p[i]=siz[i]=0,g[i]=y[i]=0;
	b.clear();
	for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)f[i][j]=0;
}
namespace pp
{
	int a[N],p[N],l[N],faf[N],res[N];bool fl=0;
	void dfs(int u,int fa)
	{
		int sum=0,son=0;
		faf[u]=fa;
		for(int v:e[u])
		{
			if(v==fa)continue;
			dfs(v,u),sum+=l[v];
			if(a[v]&&son)fl=1;
			else if(a[v])son=v;
		}
		for(int v:e[u])if(v!=fa)p[v]=l[v]*inv[sum]%mod;
		for(int v:e[u])if(v!=fa&&!a[v])p[v]=(1+mod-p[v])%mod;
		l[u]=l[son]+1;
	}
	void work1(int n)
	{
		for(int i=1;i<=n;i++)a[i]=p[i]=l[i]=res[i]=faf[i]=0;
		for(int S=0;S<(1<<(n-1));S++)
		{
			for(int i=2;i<=n;i++)a[i]=(S>>(i-2))&1;
			for(int i=1;i<=n;i++)l[i]=p[i]=0;
			fl=0,dfs(1,0);
			if(fl)continue;
			for(int i=1;i<=n;i++)
			{
				int P=1,cnt=0;
				for(int x=i;x!=1;x=faf[x])P=P*p[x]%mod,cnt+=(!a[x]);
				res[i]=(res[i]+P*cnt%mod)%mod;
			}
		}
		int ans=0;
		for(int i=1;i<=n;i++)ans=(ans+res[i])%mod;
		out(ans),putchar('\n');
	}
}
int c;
void work()
{
	int n=in();clear(n);
	for(int i=1;i<n;i++)
	{
		int u=in(),v=in();
		e[u].push_back(v),e[v].push_back(u);
	}
//	if(c<=5)return pp::work1(n);
	dp(1,0);
	int ans=0;
	for(int i=1;i<=n;i++)
	{
		int res=0;
		for(int x=i;x!=1;x=fa[x])res=(p[x]*res%mod+(1+mod-p[x])%mod*(res+1)%mod)%mod;
		ans=(ans+res)%mod;
	}
	out(ans),putchar('\n');
}
signed main()
{
//	system("fc recollector1.ans recollector.out");return 0;
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
	inv[0]=1;for(int i=1;i<N;i++)inv[i]=ksm(i,mod-2);
	c=in();for(int t=in();t--;work());
	return 0;
}
/*
0 1
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4
*/
