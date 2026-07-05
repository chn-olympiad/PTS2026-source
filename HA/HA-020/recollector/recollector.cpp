#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned long long

int read()
{
	int x=0,f=1;
	char ch=getchar();
	while (!(ch>='0'&&ch<='9'))
	{
		if (ch=='-') f=-f;
		ch=getchar();
	}
	while (ch>='0'&&ch<='9')
	{
		x=(x<<1)+(x<<3)+ch-'0';
		ch=getchar();
	}
	return x*f;
}

void prin(int x)
{
	if (x<0)
	{
		putchar('-');
		prin(-x);
		return;
	}
	if (x>9) prin(x/10);
	putchar(x%10+'0');
}

const ll MOD=998244353;

ll qpow(ll a,ll b)
{
	ll ans=1,base=a;
	while (b)
	{
		if (b&1) ans=ans*base%MOD;
		base=base*base%MOD;
		b>>=1;
	}
	return ans%MOD;
}

int n;

struct graph
{
	int nxt,to;
}
edg[10004];
int h[5003];
int cnt;

void add(int u,int v)
{
	edg[++cnt]={h[u],v};
	h[u]=cnt;
	return;
}

bool hv[5003];
int len[5003];
int siz[5003];
int fa[5003];
ll p=0;
ll ans=0,anss=0;

void ready(int u,int dad)
{
	fa[u]=dad;
	siz[u]=1;
	for (int i=h[u];i;i=edg[i].nxt)
	{
		int v=edg[i].to;
		if (v==dad) continue;
		ready(v,u);
		siz[u]+=siz[v];
	}
}

void dfs2(int u,int v)
{
	bool leaf=1;
	int sum=0;
	for (int i=h[u];i;i=edg[i].nxt)
	{
		int v=edg[i].to;
		if (v==fa[u]) continue;
		leaf=0;
		dfs2(v,u);
		sum+=len[v];
	}
	if (leaf)
	{
		len[u]=1;
		return;
	}
	for (int i=h[u];i;i=edg[i].nxt)
	{
		int v=edg[i].to;
		if (v==fa[u]) continue;
		if (hv[v])
		{
			p=p*len[v]%MOD*qpow(sum,MOD-2)%MOD;
			len[u]=len[v]+1;
		}
		else anss=(anss+siz[v])%MOD;
	}
}

void dfs(int u)
{
	if (u==n+1)
	{
		p=1;
		anss=0;
		dfs2(1,0);
		ans=(ans+anss*p)%MOD;
		return;
	}
	bool leaf=1;
	for (int i=h[u];i;i=edg[i].nxt)
	{
		int v=edg[i].to;
		if (v==fa[u]) continue;
		leaf=0;
		hv[v]=1;
		dfs(u+1);
		hv[v]=0;
	}
	if (leaf) dfs(u+1);
	return;
}

void solve()
{
	memset(h,0,sizeof(h));
	memset(edg,0,sizeof(edg));
	memset(fa,0,sizeof(fa));
	memset(hv,0,sizeof(hv));
	memset(len,0,sizeof(len));
	memset(siz,0,sizeof(siz));
	cnt=0;
	ans=0;
	
	bool spa=1;
	n=read();
	for (int i=1,u,v;i<n;i++)
	{
		u=read();
		v=read();
		if (!(u==i&&v==i+1)) spa=0;
		add(u,v);
		add(v,u);
	}
	if (spa)
	{
		putchar('0');
		return;
	}
	
	ready(1,0);
	dfs(1);
	
	printf("%lld",ans);
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	int id,t;
	id=read();
	t=read();
	while (t--)
	{
		solve();
		if (t) putchar('\n');
	}
	cout<<endl;
	
	fclose(stdin);
	fclose(stdout);
	return 0;
}
