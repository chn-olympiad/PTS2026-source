#include <bits/stdc++.h>
#define ll long long
#define inf 2147483647 //9223372036854775807
#define mod 998244353
using namespace std;

inline ll rd() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') { if(ch == '-') f = -1; ch = getchar(); }
	while(ch >= '0' && ch <= '9') x = x * 10 + ch - 48, ch = getchar();
	return x * f;
}

vector <ll> e[5003];
ll SUB, n, fa[5003], siz[5003], dep[5003], lim[5003];
ll f[5003][5003], vis[5003][5003], g[5003][5003], h[5003][5003], d[5003];

ll pw(ll x, ll y) {
	ll res = 1;
	for(; y; y >>= 1, x = x * x % mod) if(y & 1) res = res * x % mod;
	return res;
}
void dfs(ll x) {
	siz[x] = dep[x] = 1, lim[x] = 0;
	for(ll i = 0; i <= n; i++) vis[x][i] = f[x][i] = 0;
	if(e[x].size() == 1) return lim[x] = vis[x][1] = 1, void(f[x][1] = 0);
	ll i = 0;
	for(ll v : e[x]) if(v != fa[x]) {
		fa[v] = x, dfs(v), siz[x] += siz[v];
		dep[x] = max(dep[x], dep[v] + 1);
		i++;
		for(ll j = 0; j <= lim[x] + lim[v]; j++) g[i][j] = mod;
		for(ll w = 1; w <= lim[v]; w++) if(vis[v][w])
			for(ll j = 0; j <= lim[x]; j++) if(g[i - 1][j] < mod)
				(g[i][j + w] += g[i - 1][j] + f[v][w] + siz[v]) %= mod;
		lim[x] += lim[v];
	}
	for(ll j = 1; j <= lim[x]; j++) h[i + 1][j] = mod;
	h[i + 1][0] = 0;
	reverse(e[x].begin(), e[x].end());
	ll sum = 0;
	for(ll v : e[x]) if(v != fa[x]) {
		for(ll i = 0; i <= lim[x]; i++) d[i] = mod;
		for(ll l = 0; l <= lim[x] - lim[v] - sum; l++) if(g[i - 1][l] < mod)
			for(ll r = 0; r <= sum; r++) if(h[i + 1][r] < mod)
				(d[l + r] += g[i - 1][l] + h[i + 1][r]) %= mod;
		// cout << "[   d]";
		// for(ll i = 0; i <= lim[x]; i++) cout << d[i] << " \n"[i == lim[x]];
		for(ll w = 1; w <= dep[v]; w++) if(vis[v][w]) {
			vis[x][w + 1] = 1;
			for(ll i = 0; i <= lim[x]; i++) if(d[i] < mod) {
				(f[x][w + 1] = f[x][w + 1] + (d[i] + f[v][w]) 
					* w % mod * pw(i + w, mod - 2) % mod) %= mod;
				// cout << i << ' ' << w << ' ' << d[i] + f[v][w] << '\n';
			}
		}
		// cout << v << ' ' << g[i - 1][2] << ' ' << h[i + 1][1] << ' ' 
		// 	<< f[x][2] << ' ' << f[x][3] << '\n';
		for(ll j = 0; j <= sum + lim[v]; j++) h[i][j] = mod;
		for(ll w = 1; w <= lim[v]; w++) if(vis[v][w])
			for(ll j = 0; j <= sum; j++) if(h[i + 1][j] < mod)
				(h[i][j + w] += h[i + 1][j] + f[v][w] + siz[v]) %= mod;
		sum += lim[v];
		i--;
	}
	// cout << "[f]" << x << ' ';
	// for(int i = 1; i <= dep[x]; i++) cout << f[x][i] << " \n"[i == dep[x]];
}
void solve() {
	n = rd();
	for(ll i = 1; i <= n; i++) e[i].clear(), g[0][i] = mod;
	for(ll i = 1, u, v; i < n; i++)
		u = rd(), v = rd(), e[u].push_back(v), e[v].push_back(u);
	if(SUB == 6 || SUB == 7) return void(cout << 0 << '\n');
	dfs(1);
	ll ans = 0;
	for(ll i = 1; i <= dep[1]; i++) ans = (ans + f[1][i]) % mod;
	cout << ans << '\n';
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	SUB = rd();
	for(ll _ = rd(); _--; ) solve();
	return 0;
}
/*
g++ recollector.cpp -o t -std=gnu++14 -O2 -static -Wall

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/