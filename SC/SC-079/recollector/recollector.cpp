#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;

inline int read()
{
	int x=0,fu=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')fu=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*fu;
}
void write(int x)
{
	if(x<0)	putchar('-'),x=-x;
	if(x<10){putchar(x+'0');return;}
	write(x/10);putchar(x%10+'0');
}
const int N=5010,mod=998244353;
int qmi(int x,int y)
{
	int res=1;
	while(y)
	{
		if(y&1)	res=res*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return res;
}
int inv[N];
int n,ans;
vector<int>ed[N];
bool leaf[N];
int siz[N];
vector<pii>val[N];
int dt[N];
int f[2][N];
void dfs(int u,int fa)
{
	siz[u]=1;
	for(int v:ed[u])
	{
		if(v==fa)	continue;
		leaf[u]=false;
		dfs(v,u);
		siz[u]+=siz[v];
	}
	if(leaf[u])
	{
		val[u].push_back({1,1});
		return;
	}
	memset(dt,0,sizeof(dt));
	for(int v:ed[u])
	{
		if(v==fa)	continue;
		bool op=0;
		memset(f[op],0,sizeof(f[op]));
		f[op][0]=1;
		for(int k:ed[u])
		{
			if(k==fa||k==v)	continue;
			op^=1;
			memset(f[op],0,sizeof(f[op]));
			for(int i=n;i>=1;i--)
			{
				for(pii x:val[k])
				{
					if(x.fi>i)	break;
					f[op][i]=(f[op][i]+f[op^1][i-x.fi]*x.se%mod)%mod;
				}
			}
		}
		for(int i=0;i<=n;i++)
		{
			if(f[op][i]==0)	continue;
			for(pii x:val[v])
			{
				int s=(x.se*f[op][i]%mod)*(i*inv[x.fi+i]%mod)%mod;
				int invs=(x.se*f[op][i]%mod)*(x.fi*inv[x.fi+i]%mod)%mod;
				if(invs)	dt[x.fi+1]=(dt[x.fi+1]+invs)%mod;
				ans=(ans+s*siz[v]%mod)%mod;
//				ans=(ans+invs*(siz[u]-siz[v]-1)%mod)%mod;
			}
		}
	}
	for(int i=1;i<=n;i++)
		if(dt[i])	val[u].push_back({i,dt[i]});
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	int cid=read(),T=read();
	for(int i=1;i<N;i++)	inv[i]=qmi(i,mod-2);
	while(T--)
	{
		ans=0;
		n=read();
		for(int i=1;i<=n;i++)	ed[i].clear(),val[i].clear(),leaf[i]=true;
		for(int i=1;i<n;i++)
		{
			int u=read(),v=read();
			ed[u].push_back(v),ed[v].push_back(u);
		}
		dfs(1,0);
		write(ans),puts("");
	}
	return 0;
}