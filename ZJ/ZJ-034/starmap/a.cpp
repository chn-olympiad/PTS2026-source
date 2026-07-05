#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector < int >;
using pii = pair < int, int >;
#define pb push_back
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define qio() cin.tie(0) -> sync_with_stdio(0)
#define L(i, l, r) for (int i = l; i <= (int)(r); i++)
#define R(i, r, l) for (int i = r; i >= (int)(l); i--)

#define popc __builtin_popcount

const int N = 503;

int testid;
void init(int c, int t) {
	testid = c;
}

int n, m, k, p;
vi G[N];
/*
namespace BF {
	int adj[N];
	vi state;
	void solve() {
		memset(adj, 0, sizeof adj);
		state.clear();
		L(s, 0, (1 << n) - 1) {
			if (popc(s) == k) state.pb(s);
		}
		L(i, 0, n - 1) {
			for (auto v : G[i + 1]) {
				adj[i] |= 1 << (v - 1);
			}
		}
		vector < vi > ans;
		int sum = m, ed = -1, maxm = m;
		L(_, 1, p) {
			int es = 1e9, st = -1;
			for (auto s : state) {
				int cnt = 0;
				L(i, 0, n - 1) if (s >> i & 1) {
					cnt += popc(adj[i] & s);
				}
				cnt >>= 1;
				if (cnt < es) es = cnt, st = s;
			}
			if (st == -1) break;
			int delt = k * (k - 1) / 2 - 2 * es;
			sum += delt;
			vi vec;
			L(i, 0, n - 1) if (st >> i & 1) {
				adj[i] ^= st ^ 1 << i;
				vec.pb(i + 1);
			}
			ans.pb(vec);
			if (sum > maxm) {
				maxm = sum;
				ed = sz(vec) - 1;
			}
		}
		report(sum);
		L(i, 0, ed) invert(ans[i]);
	}
}
*/
namespace K3 {
	int E[N][N];
	void solve() {
		memset(E, 0, sizeof E);
		L(u, 1, n) for (auto v : G[u]) {
			E[u][v] = 1;
		}
		vector < vi > ans;
		queue < pii > Q;
		L(u, 1, n) L(v, u + 1, n) if (!E[u][v]) {
			Q.push({u, v});
		}
		for (; sz(Q) && sz(ans) < p; Q.pop()) {
			auto [u, v] = Q.front();
			if (E[u][v]) continue;
			L(x, 1, n) if (x != u && x != v) {
				if (!E[x][u] + !E[x][v]) {
					ans.pb({x, u, v});
					E[u][v] ^= 1, E[v][u] ^= 1;
					E[x][u] ^= 1, E[u][x] ^= 1;
					E[v][x] ^= 1, E[x][v] ^= 1;
					if (!E[x][u]) Q.push({x, u});
					if (!E[x][v]) Q.push({x, v});
					break;
				}
			}
		}
		int sum = 0;
		L(u, 1, n) L(v, u + 1, n) {
			sum += E[u][v];
		}
		report(sum);
		for (auto vec : ans) invert(vec);
	}
}

namespace LUANGAO {
	int es[N], vs[N], fa[N];
	inline int find(int x) {
		return x == fa[x] ? x : fa[x] = find(fa[x]);
	}
	inline void merge(int x, int y) {
		if ((x = find(x)) == (y = find(y))) return;
		fa[x] = y, vs[y] += vs[x], es[y] += es[x];
	}
	void solve() {
		iota(fa, fa + n + 1, 0);
		fill(es, es + n + 1, 0);
		fill(vs, vs + n + 1, 1);
		L(u, 1, n) for (auto v : G[u]) {
			if (v > u) merge(u, v);
		}
		int ans = 0;
		L(u, 1, n) if (fa[u] == u) {
			ans += min(k - 2, es[u]
		}
	}
}

void starmap(int _n, int _m, int _k, int _p, vi U, vi V) {
	n = _n, m = _m, k = _k, p = _p;
	L(i, 1, n) vi().swap(G[i]);
	L(i, 0, m - 1) {
		G[U[i]].pb(V[i]);
		G[V[i]].pb(U[i]);
	}
	if (k == 3) {
		K3::solve();
		return;
	} 
	LUANGAO::solve();
}
