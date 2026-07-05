#include<bits/stdc++.h>
using ll=long long;
using namespace std;
constexpr int mod=998244353;
constexpr int N=5e3+5;
int n;
int s[N], mx[N];
vector<int> e[N];
ll f[N][N], now[N], l[N], res, inv[N], siz[N];
ll qpow(ll a, ll b)
{
	ll res=1;
	for(; b; b>>=1, a=a*a%mod)if(b&1)res=res*a%mod;
	return res;
}
void dfs(int x, int fa)
{
	vector<vector<ll>>pre(e[x].size()+1);
	vector<vector<ll>>suf(e[x].size()+2);
	vector<int>l;
	l.push_back(0);
	s[x]=mx[x]=0;
	pre[0].resize(1);
	pre[0][0]=1;
	int cnt=0;
	siz[x]=1;
	for(auto v : e[x])
	{
		if(v==fa)continue;
		dfs(v, x);
		siz[x]+=siz[v];
		++cnt;
		pre[cnt].resize(s[x]+mx[v]+1, 0);
		for(int i=0; i<=s[x]; i++)
		{
			for(int j=0; j<=mx[v]; j++)
			{
				pre[cnt][i+j]=(pre[cnt][i+j]+pre[cnt-1][i]*f[v][j]%mod)%mod;
			}
		}
		s[x]+=mx[v];
		mx[x]=max(mx[x], mx[v]);
		l.push_back(s[x]);
	}
	reverse(e[x].begin(), e[x].end());
	cnt++;
	suf[cnt].resize(1, 1);
	s[x]=0;
	for(auto v : e[x])
	{
		if(v==fa)continue;
		--cnt;
		for(int i=0; i<=l[cnt-1]+s[x]; i++)now[i]=0;
		for(int i=0; i<=l[cnt-1]; i++)
		{
			for(int j=0; j<=s[x]; j++)
			{
				now[i+j]=(now[i+j]+pre[cnt-1][i]*suf[cnt+1][j]%mod)%mod;
			}
		}
		for(int i=0; i<=l[cnt-1]+s[x]; i++)
		{
			for(int j=0; j<=mx[v]; j++)
			{
				if(!now[i] || !f[v][j])continue;
				res=(res+now[i]*f[v][j]%mod*siz[v]%mod*inv[i+j]%mod*i%mod)%mod;
				f[x][j+1]=(f[x][j+1]+now[i]*f[v][j]%mod*inv[i+j]%mod*j%mod)%mod;
			}
		}
		suf[cnt].resize(s[x]+mx[v]+1, 0);
		for(int i=0; i<=s[x]; i++)
		{
			for(int j=0; j<=mx[v]; j++)
			{
				suf[cnt][i+j]=(suf[cnt][i+j]+suf[cnt+1][i]*f[v][j]%mod)%mod;
			}
		}
		s[x]+=mx[v];
	}
	mx[x]++;
	if(e[x].size()==1)
	{
		f[x][1]=1;
	}
}
void work()
{
	cin>>n;
	for(int i=1; i<=n; i++)e[i].clear();
	for(int i=1; i<=n; i++)inv[i]=qpow(i, mod-2);
	memset(f, 0, sizeof f);
	for(int i=1, u, v; i<n; i++)
	{
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	res=0;
	dfs(1, 0);
	printf("%lld\n", res);
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int c, T;
	cin>>c>>T;
	while(T--)work();
	cerr<<clock();
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/