/*
I love Chtholly forever.
If happiness has a color, it must be the blue dyed by the last red.
==
0
3
1 2
3 2
*/

#include <bits/stdc++.h>
using namespace std;

namespace s2Si3nE3 {
	#define fi first
	#define se second
	#define pb push_back
	#define ppcnt __builtin_popcountll
	#define lob lower_bound
	#define upb upper_bound
	#define all(x) (x).begin(), (x).end()
	#define lwobit(x) ((x) & -(x))
	#define rep(i, l, r) for(ll i = (l); i <= (r); ++ i)
	#define per(i, r, l) for(ll i = (r); i >= (l); -- i)
	#define fo(i, n) rep(i, 1, n)
	#define vec vector
	#define pq priority_queue
	using ll = long long;
	using pll = pair<ll, ll>;
	using str = string;
	using db = double;
	template <typename T> void ckmin(T& x, T y) { if(y < x) x = y; }
	template <typename T> void ckmax(T& x, T y) { if(y > x) x = y; }
}
using namespace s2Si3nE3;

const ll N = 1e5 + 5, M = 20;
ll id, n, m, x, y, ox, oy, R, root, st[M][N], dfn[N], tot, fa[N], dep[N];
vec<ll> g[N];

ll merge(ll x, ll y) {
	return dfn[x] < dfn[y] ? x : y;
}

void dfs(ll x, ll f) {
	fa[x] = f;
	dep[x] = dep[f] + 1;
	dfn[x] = ++ tot;
	st[0][dfn[x]] = fa[x];
	for(ll to : g[x]) {
		if(to == f) continue;
		dfs(to, x);
	}
}

ll lca(ll l, ll r) {
	if(l == r) return l;
	if((l = dfn[l]) > (r = dfn[r])) swap(l, r);
	ll d = __lg(r - l); l ++;
	return merge(st[d][l], st[d][r - (1 << d) + 1]);
}

ll f(ll x, ll y) {
	if(x == root) return y == root ? 1 : 2;
	if(x == y) return 1;
	return y == root ? 2 : 3;
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(nullptr);
	cin >> id;
	if(id == 1) {
		cin >> n;
		ll lx = 0, ly = 0;
		fo(i, n - 1) {
			cin >> x >> y;
			if(lx == x || ly == x) root = x;
			if(ly == y || lx == y) root = y;
			lx = x, ly = y;
		}
		if(!root) root = 1;
		cin >> m;
		fo(_, m) {
			cin >> x >> y >> ox >> oy >> R;
			vec<ll> u, v;
			u.pb(x), v.pb(y);
			if(ox && x != y) {
				u.pb(y);
				if(x != root && y != root) u.pb(root);
			}
			if(oy && x != y) {
				v.pb(x);
				if(x != root && y != root) v.pb(root);				
			}
			ll ans = 0;
			for(ll s : u) {
				for(ll t : v) {
					if(f(s, t) <= R) {
						ans ++;
					}
				}
			}
			cout << ans << '\n';
		}		
		return 0;
	}
	if(id == 2) {
		cin >> n;
		fo(i, n - 1) {
			cin >> x >> y;
			g[x].pb(y), g[y].pb(x);
		}
		dfs(1, 0);
		fo(j, __lg(n)) {
			fo(i, n - (1 << j) + 1) {
				st[j][i] = merge(st[j - 1][i], st[j - 1][i + (1 << j - 1)]);
			}
		}
		cin >> m;
		fo(_, m) {
			cin >> x >> y >> ox >> oy >> R;
			ll ans = 0;
			if(ox ^ oy) ans = 1;
			else {
				if(!ox) {
					ans = x == y;
				} else {
					ans = dep[x] + dep[y] - 2 * dep[lca(x, y)] + 1;
				}
			}
			cout << ans << '\n';
		}		
		return 0;
	}	
	return 0;
}

