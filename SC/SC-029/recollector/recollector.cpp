#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define u32 unsigned int
#define u64 unsigned ll
const u64 mod = 998244353;
const int N = 5000;
void Mod(u32 &a){if(a >= mod)a -= mod;}
int n,u,v;
int h[N + 5],siz[N + 5];
u32 ans;
u32 inv[N + 5];
u32 f[N + 5],nf[N + 5];
u32 g[N + 5][N + 5];
vector <int> e[N + 5];
u32 qpow(u32 a,ll b)
{
	u32 res = 1;
	while(b)
	{
		if(b & 1)res = (u64)res * a % mod;
		a = (u64)a * a % mod;b >>= 1;
	}
	return res;
}
void dfs(int u,int fa)
{
	memset(g[u],0,sizeof(g[u]));
	int flag = 0;
	siz[u] = 1;
	h[u] = 0;
	for(auto v : e[u])
	if(v != fa)
	{
		flag = 1;
		dfs(v,u);
		siz[u] += siz[v];
	}
	if(!flag)
	{
		h[u]++;
		g[u][1] = 1;
		return;
	}
	memset(f,0,sizeof(f));
	f[0] = 1;
	int sum = 0;
	for(auto v : e[u])
	if(v != fa)
	{
		memset(nf,0,sizeof(nf));
		for(int i = 0;i <= sum;i++)
			for(int j = 1;j <= h[v];j++)
				nf[i + j] = (nf[i + j] + (u64)f[i] * g[v][j]) % mod;
		memcpy(f,nf,sizeof(f));
		sum += h[v];
		h[u] = max(h[u],h[v]);
	}
	for(auto v : e[u])
	if(v != fa)
	{
		for(int i = 1;i <= sum;i++)nf[i] = 0;
		u32 _inv = qpow(g[v][h[v]],mod - 2);
		for(int i = sum - h[v];~i;i--)
		{
			u32 now = 0;
			for(int j = 1;j < h[v];j++)
				now = (now + (u64)nf[i + h[v] - j] * g[v][j]) % mod;
			nf[i] = (u64)(f[i + h[v]] + mod - now) * _inv % mod;
		}
		for(int i = 0;i <= sum - h[v];i++)
		{
			for(int j = 0;j <= h[v];j++)
			{
				u32 nowi = (u64)nf[i] * g[v][j] % mod * i % mod * inv[i + j] % mod;
				u32 nowj = (u64)nf[i] * g[v][j] % mod * j % mod * inv[i + j] % mod;
				ans = (ans + (u64)nowi * siz[v]) % mod;
				Mod(g[u][j + 1] += nowj);
			}
		}
	}
	h[u]++;
}
void solve()
{
	cin>>n;
	for(int i = 1;i <= n;i++)
		e[i].clear();
	for(int i = 1;i < n;i++)
	{
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	ans = 0;
	dfs(1,0);
	cout<<ans<<"\n";
}
void init(int n)
{
	inv[0] = inv[1] = 1;
	for(int i = 2;i <= n;i++)
		inv[i] = (u64)inv[mod % i] * (mod - mod / i) % mod;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0); 
	init(N);
	int id,t;
	cin>>id>>t;
	while(t--)solve();
}
/*
g++ -o recollector recollector.cpp -std=c++14 -O2 -static -Wall
./recollector<recollector2.in
diff recollector.out recollector2.ans
./recollector<recollector3.in
diff recollector.out recollector3.ans
./recollector<recollector4.in
diff recollector.out recollector4.ans
./recollector<recollector5.in
diff recollector.out recollector5.ans
./recollector<recollector6.in
diff recollector.out recollector6.ans
./recollector<recollector7.in
diff recollector.out recollector7.ans
*/