#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 5000; 
const int mod = 998244353; 

int n;

vector<int> G[N];

ll f[N][N];

ll l[N][N];

int dep[N];

ll qpow(ll a, int b)
{
	ll res = 1;
	
	while(b)
	{
		if(b & 1)(res *= a) %= mod;
		(a *= a) %= mod;
		b >>= 1;
	}
	
	return res;
}

void init()
{
	for(int i(1); i <= n; ++i)
		G[i].clear();
	
	memset(l, 0, sizeof l);
	memset(f, 0, sizeof f);
	
	for(int i(1); i <= n; ++i)
		l[i][1] = 1;
}

void dp(int u, int pre)
{
	for(int v : G[u])
	{
		if(v == pre)continue;
		
		dp(v, u);
		
		dep[u] = max(dep[u], dep[v] + 1);
	}
	
	vector<ll> sum(n + 1);
	
	ll res = 0;
	
	vector<ll> sump(n + 1);
	ll resp = 0;
	
	for(int v : G[u])
		for(int i(1); i <= dep[v] + 1; ++i)
			(sum[i] += l[v][i] * i % mod) %= mod, (sump[v] += l[v][i] * i % mod) %= mod, (res += l[v][i] * i % mod) %= mod;
	
	for(int i(2); i <= dep[u] + 1; ++i)
		l[u][i] = sum[i - 1] * qpow(res, mod - 2);;

	for(int i(1); i <= dep[u] + 1; ++i)
	{
		for(int v : G[u])
		{
			f[u][i] += f[v][i - 1] * (i - 1) * qpow(((res - sump[v] + i - 1) % mod + mod) % mod, mod - 2);
			
			f[u][i] %= mod;
			
			f[u][i] += f[v][i] * ((res - sump[v]) % mod + mod) % mod * qpow(((res - sump[v] + i - 1) % mod + mod) % mod, mod - 2);
			
			f[u][i] %= mod;
		}
	}
	
	if(G[u].size() == 1 && u != 1)
	{
		f[u][1] = 1;
	}
}

void Sol()
{
	cin >> n;
	
	init();
	
	for(int i(1), u, v; i < n; ++i)
		cin >> u >> v, G[u].emplace_back(v), G[v].emplace_back(u);
		
	dp(1, 0);
	
	ll ans = 0;
	
	for(int i(1); i <= n; ++i)
		(ans += f[1][i] * i % mod) %= mod;
		
	cout << ans << '\n';
}

int main()
{
	cin.tie(0) -> sync_with_stdio(false); 

	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);

	int C, T;
	
	cin >> C >> T;
	
	while(T--)Sol();

	return 0;
}
