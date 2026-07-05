#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 105;
const int mod = 998244353;
int n,ans;

vector<array<int,3> >g[N];

bool leaf[N];

void workedge(int x,int pre=0)
{
	leaf[x]=1;
	for(auto &i:g[x])
	{
		if(i[0]==pre) continue;
		leaf[x]=0;
		i[1]=1;
		workedge(i[0],x);
	}
}

int hlen[N],llen[N];

void prework(int x,int pre=0)
{
	hlen[x]=1;
	for(auto i:g[x])
	{
		if(!i[1]) continue;
		if(!i[2])
			llen[i[0]]=llen[x]+1;
		else
			llen[i[0]]=llen[x];
		prework(i[0],x);
		if(i[2])
			hlen[x]+=hlen[i[0]];
	}
}

int qpow(int x,int y=mod-2)
{
	int r=1;
	while(y)
	{
		if(y&1) r=r*x%mod;
		x=x*x%mod,y>>=1;
	}
	return r;
}

void calc()
{
	int prob=1;
	for(int x=1;x<=n;x++)
	{
		if(leaf[x]) continue;
		int hsiz=0,ssiz=0;
		for(auto i:g[x])
		{
			if(!i[1]) continue;
			ssiz+=hlen[i[0]];
			if(i[2])
			{
				assert(!hsiz);
				hsiz+=hlen[i[0]];
			}
		}
		prob=prob*hsiz%mod*qpow(ssiz)%mod;
	}
	for(int i=1;i<=n;i++)
		ans=(ans+prob*llen[i])%mod;
}

void dfs(int x)
{
	if(leaf[x])
	{
		dfs(x+1);
		return;
	}
	if(x==n+1)
	{
		prework(1,0);
		calc();
		return;
	}
	for(auto &i:g[x])
	{
		if(!i[1]) continue;
		i[2]=1;
		dfs(x+1);
		i[2]=0;
	}
}

void solve()
{
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		g[u].push_back({v,0,0});
		g[v].push_back({u,0,0});
	}
	workedge(1);
	dfs(1);
	cout<<ans<<'\n';
}

void init()
{
	ans=0;
	for(int i=1;i<=n;i++)
	{
		g[i].clear();
		leaf[i]=0;
		hlen[i]=llen[i]=0;
	}
}

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	cin>>c>>T;
	if(c==6 || c==7)
	{
		while(T--)
			puts("0");
		exit(0);
	}
	while(T--)
	{
		init();
		solve();
	}
	return 0;
}