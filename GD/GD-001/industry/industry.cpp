#include <bits/stdc++.h>
#define ll int
#define LL long long
#define uLL unsigned LL
#define fi first
#define se second
#define mkp make_pair
#define pb push_back
using namespace std;
const ll maxn = 2e5 + 10;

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

ll _, n, m, f[maxn], cnt, q[maxn], l, r;
ll par[maxn], tf[maxn], tot, deg[maxn];
uLL hsh[maxn];
vector <ll> to[maxn], g[maxn];

uLL shift(uLL x) {
	x ^= x << 5;
	x ^= x >> 13;
	x ^= x << 8;
	return x;
}

void dfs1(ll u, ll fa = 0) {
	par[u] = fa;
	for(ll v: to[u])
		if(v ^ fa) {
			dfs1(v, u);
			g[v].pb(u), ++deg[u];
		}
}
void dfs2(ll u, ll fa = 0) {
	for(ll v: to[u])
		if(v ^ fa)
			for(ll x: to[u])
				if(x != fa && x != v) g[v].pb(x + n), ++deg[x + n];
	for(ll v: to[u])
		if(v ^ fa) {
			if(u > 1) g[u + n].pb(v + n), ++deg[v + n];
			dfs2(v, u);
		}
}

ll s[maxn], t[maxn], d[maxn], ans[maxn], cc[maxn];
bool vis[maxn];
vector <ll> vec[maxn];

struct BIT {
	ll dat[maxn];
	void add(ll x, ll v) { for(; x <= cnt; x += x & -x) dat[x] += v; }
	ll ask(ll x) { ll v = 0; for(; x; x -= x & -x) v += dat[x]; return v; }
} tr;

ll tson[maxn];
void dfs(ll u, ll fa = 0) {
	tr.add(f[u], -1);
	for(ll i: vec[u]) {
		if(t[i] == s[i]) ans[i] = 1;
		else {
			ll x = (vis[t[i]]? f[tson[t[i]] + n] : f[t[i]]);
			ans[i] = (n - tr.ask(x) < d[i]);
		}
	} vis[u] = true;
	for(ll v: to[u])
		if(v ^ fa) {
			tr.add(f[v + n], 1);
			tson[u] = v, dfs(v, u);
			tr.add(f[v + n], -1);
		}
	tr.add(f[u], 1);
	vis[u] = false;
}

namespace subA {
	void solve() {
		rd(m);
		ll x = 1;
		while(n > 2 && to[x].size() == 1) ++x;
		while(m--) {
			ll s, t, o1, o2, d;
			rd(s), rd(t), rd(o1), rd(o2), rd(d);
			vector <ll> S, T; S.pb(s), T.pb(t);
			if(o1 && s != t) {
				if(s != x && t != x) S.pb(x);
				S.pb(t);
			}
			if(o2 && s != t) {
				if(s != x && t != x) T.pb(x);
				T.pb(s);
			}
			ll res = 0;
			for(ll u: S)
				for(ll v: T) {
					ll rk;
					if(u == v) rk = 1;
					else if(v == x || u == x) rk = 2;
					else rk = 3;
					res += (rk <= d);
				}
			printf("%d\n", res);
		} exit(0);
	}
}

namespace sub2 {
	ll d[maxn][20], dep[maxn];
	void dfs(ll u, ll fa = 0) {
		dep[u] = dep[fa] + 1;
		d[u][0] = fa;
		for(ll i = 1; i < 20; i++) d[u][i] = d[d[u][i - 1]][i - 1];
		for(ll v: to[u])
			if(v ^ fa) {
				dfs(v, u);
			}
	}
	ll lca(ll u, ll v) {
		if(dep[u] < dep[v]) swap(u, v);
		ll t = dep[u] - dep[v];
		for(ll i = 0; i < 20; i++)
			if(t & (1 << i)) u = d[u][i];
		if(u == v) return u;
		for(ll i = 19; ~i; i--)
			if(d[u][i] ^ d[v][i]) u = d[u][i], v = d[v][i];
		return d[u][0];
	}
	ll dist(ll u, ll v) { return dep[u] + dep[v] - 2 * dep[lca(u, v)] + 1; }
	void solve() {
		dfs(1);
		rd(m);
		while(m--) {
			ll s, t, o1, o2, d;
			rd(s), rd(t), rd(o1), rd(o2), rd(d);
			if(s != t && o1 + o2 == 0) puts("0");
			else if(o1 + o2 < 2) puts("1");
			else printf("%d\n", dist(s, t));
		} exit(0);
	}
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	rd(_), rd(n);
	for(ll i = 1; i < n; i++) {
		ll u, v; rd(u), rd(v);
		to[u].pb(v), to[v].pb(u);
	}
	if(_ == 1) subA::solve();
	if(_ == 2) sub2::solve();
	dfs1(1);
	dfs2(1);
	l = 1, r = 0;
	for(ll i = 1; i <= 2 * n; i++)
		if(!deg[i] && i != n + 1) q[++r] = i, hsh[i] = 1;
	ll lst = 0;
	while(l <= r) {
		ll p = l;
		while(p < r && hsh[q[p + 1]] == hsh[q[l]]) ++p;
		vector <ll> S, T; ++cnt;
		lst = q[l];
		for(ll i = l; i <= p; i++) {
			ll u = q[i]; f[u] = cnt;
			for(ll v: g[u]) {
//				if(v == 139497)
//					puts("RC");
				hsh[v] += hsh[u];
				if(!cc[v]) T.pb(v); ++cc[v];
				if(!--deg[v]) S.pb(v);
			}
		} l = p + 1;
		if(!T.empty()) {
			sort(T.begin(), T.end(), [](ll i, ll j) {
				return cc[i] ^ cc[j]? cc[i] < cc[j] : tf[i] < tf[j];
			});
			for(ll x: T) tf[x] = ++tot, cc[x] = 0;
		}
		if(!S.empty()) {
			sort(S.begin(), S.end(), [](ll i, ll j) {
				return tf[i] < tf[j];
			});
			for(ll x: S) q[++r] = x, hsh[x] = shift(hsh[x]) + 1, assert(!vis[x]), vis[x] = true;
		}
	} 
//	for(ll i = 1; i <= 2 * n; i++) printf("f[%d] = %d\n", i, f[i]);
	for(ll i = 1; i <= n; i++) tr.add(f[i], 1);
	rd(m);
	for(ll i = 1; i <= m; i++) {
		ll o1, o2;
		rd(s[i]), rd(t[i]), rd(o1), rd(o2), rd(d[i]);
		vec[s[i]].pb(i);
	}
	memset(vis, 0, sizeof vis);
	dfs(1);
	for(ll i = 1; i <= m; i++) printf("%d\n", ans[i]);
	return 0;
}
