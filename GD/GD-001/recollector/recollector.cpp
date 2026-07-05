#include <bits/stdc++.h>
#define ll int
#define LL long long
#define uLL unsigned LL
#define fi first
#define se second
#define mkp make_pair
#define pb push_back
using namespace std;
const ll maxn = 5010, mod = 998244353;
template <class T1, class T2> void add(T1 &x, const T2 y) { x = x + y >= mod? x + y - mod : x + y; }
template <class T1, class T2> void sub(T1 &x, const T2 y) { x = x < y? x + mod - y : x - y; }
template <class T>
void rd(T &x) {
	char ch; bool f = 0;
	while(!isdigit(ch = getchar()))
		if(ch == '-') f = 1;
	x = ch - '0';
	while(isdigit(ch = getchar()))
		x = (x << 1) + (x << 3) + ch - '0';
	if(f) x = -x;
}

ll _, T, n, ans, f[maxn][maxn], t[maxn][maxn], g[maxn], h[maxn], d[maxn], siz[maxn];
ll inv[maxn];
vector <ll> to[maxn];

void dfs(ll u, ll fa = 0) {
	siz[u] = 1;
	if(fa) {
		for(auto it = to[u].begin(); ; it++)
			if(*it == fa) { to[u].erase(it); break; }
	}
	if(to[u].empty()) {
		f[u][1] = 1;
		return;
	}
	for(ll v: to[u]) dfs(v, u);
	memset(g, 0, sizeof g), g[0] = 1;
	for(ll v: to[u]) {
		memset(d, 0, sizeof d);
		for(ll i = 0; i < siz[u]; i++)
			for(ll j = 1; j <= siz[v]; j++)
				add(d[i + j], (LL) g[i] * f[v][j] %mod);
		siz[u] += siz[v];
		memcpy(g, d, sizeof g);
		memcpy(t[v], d, sizeof d);
	}
	for(ll i = 0; i <= siz[u]; i++) h[i] = 1;
	for(ll c = (ll) to[u].size() - 1; ~c; c--) {
		ll v = to[u][c], k = (c > 0? to[u][c - 1] : 0);
		siz[u] -= siz[v];
		ll res = 1;
		for(ll i = 0; i < siz[u]; i++)
			for(ll j = 1; j <= siz[v]; j++) {
				ll w = (LL) f[v][j] * h[i + j] %mod * j %mod * inv[i + j] %mod * (k? t[k][i] : (i == 0)) %mod;
				sub(res, w);
				add(f[u][j + 1], w);
			}
		add(ans, (LL) res * siz[v] %mod);
		memset(d, 0, sizeof d);
		for(ll i = 0; i < siz[u]; i++)
			for(ll j = 1; j <= siz[v]; j++)
				add(d[i], (LL) h[i + j] * f[v][j] %mod * i %mod * inv[i + j] %mod);
		memcpy(h, d, sizeof h);
	}
	for(ll v: to[u]) siz[u] += siz[v];
}

void solve() {
	rd(n); ans = 0;
	for(ll i = 1; i <= n; i++) to[i].clear(), siz[i] = 0;
	for(ll i = 0; i <= n; i++)
		for(ll j = 0; j <= n; j++) f[i][j] = t[i][j] = 0;
	for(ll i = 1; i < n; i++) {
		ll u, v; rd(u), rd(v);
		to[u].pb(v), to[v].pb(u);
	}
	dfs(1);
	printf("%d\n", ans);
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	inv[1] = 1;
	for(ll i = 2; i <= 5000; i++)
		inv[i] = (LL) inv[mod % i] * (mod - mod / i) %mod;
	rd(_), rd(T); while(T--) solve();
	return 0;
}
