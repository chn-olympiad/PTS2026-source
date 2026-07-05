#include<bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr int N = 5010, mod = 998244353;
ll c, t, n, top[N], son[N], sz[N], len[N], lent[N], inv[N * 100], fath[N], ans;
vector<int> G[N];
ll gl[N], al[N];
inline void dfs(int rot, int fa)
{
	sz[rot] = 1;fath[rot] = fa;
	for(auto p : G[rot])
		if(p != fa)
		{
			dfs(p, rot);
			sz[rot] += sz[p];
			son[rot] = sz[p] > sz[son[rot]] ? p : son[rot];
		}
}
inline void dfs2(int tp, int rot)
{
	top[rot] = tp;len[tp] ++;
	if(rot != tp) lent[rot] = lent[fath[rot]] + 1;
	if(son[rot]) dfs2(tp, son[rot]);
	for(auto p : G[rot]) 
		if(p != fath[rot] && p != son[rot])
	 		dfs2(p, p); 
}
inline void dfs3(int rot)
{
	ll now = 0;
	for(auto p : G[rot])
		if(p != fath[rot])
		{
			dfs3(p);
			now += len[top[p]] - lent[p];
		}
	al[rot] = now;
	for(auto p : G[rot]) gl[p] = (len[top[p]] - lent[p]) * inv[now];
}
inline void dfs4(int rot, vector<pair<ll, ll> > l)
{
	for(auto p : G[rot])
	{
		if(p == fath[rot]) continue;
		vector<pair<ll, ll> > u = l, v = l;
		for(auto &s : v)
		{
			s.first *= gl[p];s.first %= mod;
			ans += s.first * s.second % mod;
		}
		for(auto &s : u)
		{
 			s.first *= ((al[rot] - len[top[p]] + lent[p]) * inv[al[rot]]);s.first %= mod;s.second += 1;
			ans += s.first * s.second % mod;ans %= mod;
		}
		vector<pair<ll, ll> > uu;
		for(auto s : v) uu.push_back(s);
		for(auto s : u) uu.push_back(s);
		dfs4(p, uu);
	}
}
inline ll ksm(ll x, ll y)
{
	ll res = 1;
	while(y)
	{
		if(y & 1) res *= x, res %= mod;
		x *= x;x %= mod;y >>= 1;
	}
	return res;
}
inline void init()
{
	for(int i = 1;i <= n;i ++) G[i].clear(), sz[i] = top[i] = len[i] = lent[i] = fath[i] = son[i] = gl[i] = al[i] = 0;
	ans = 0;
}
int main()
{
	ios::sync_with_stdio(false);cin.tie(0), cout.tie(0);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> c >> t;
	for(int i = 1;i <= 1e5;i ++) inv[i] = ksm(i, mod - 2);
	while(t --)
	{
		bool f = 1;
		cin >> n;
		init();
		for(int i = 1;i < n;i ++)
		{
			int u, v;cin >> u >> v;
			G[u].push_back(v), G[v].push_back(u);
			if(u != i || v != i + 1) f = 0;
		}
		if(f){cout << 0 << '\n';continue;}
		dfs(1, 0);
		dfs2(1, 1);	
		dfs3(1);
		vector<pair<ll, ll> > v;
		v.push_back({1, 0});
		dfs4(1, v);
		cout << (ans + mod) % mod << '\n';
	}
	return 0;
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
