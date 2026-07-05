#include <bits/stdc++.h>
using namespace std;

namespace gxk {
	void main() ;
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
	gxk::main();
	return 0;
}

// ---

#define int long long
namespace gxk {
	constexpr int maxn = 100010;
	
	int C, n, m, deg[maxn];
	vector <int> G[maxn];
	
	struct shupou {
		int fa[maxn], szz[maxn], szzz[maxn], deep[maxn], sz[maxn], hs[maxn], dfn[maxn], nowdfn, rev[maxn], top[maxn], ddp[maxn];
		void dfs1(int u) {
			sz[u] = 1;
			ddp[u] = 1;
			int maxx = 0;
			for (auto to : G[u]) {
				if (to == fa[u]) continue;
				fa[to] = u;
				deep[to] = deep[u] + 1;
				dfs1(to);
				ddp[u] = max(ddp[u], ddp[to] + 1);
				sz[u] += sz[to];
				szz[u] += szz[to];
				szzz[u] += szzz[to];
				if (sz[to] > maxx) maxx = sz[to], hs[u] = to;
			}
			if (ddp[u] == 1) szz[u] = 1;
			if (ddp[u] == 2) szzz[u] = 1;
			return ;
		}
		void dfs2(int u) {
			dfn[u] = ++nowdfn;
			rev[nowdfn] = u;
			if (hs[u]) {
				top[hs[u]] = top[u];
				dfs2(hs[u]);
			}
			for (auto to : G[u]) {
				if (to == fa[u] || to == hs[u]) continue;
				top[to] = to;
				dfs2(to);
			}
			return ;
		}
		void init(int r) {
			top[r] = r;
			dfs1(r);
			dfs2(r);
			return ;
		}
		int lca(int x, int y) {
			if (top[x] == top[y]) {
				if (deep[x] > deep[y]) swap(x, y);
				return x;
			}
			if (deep[top[x]] < deep[top[y]]) swap(x, y);
			return lca(fa[top[x]], y);
		}
		int dis(int x, int y) {
			int l = lca(x, y);
			return deep[x] + deep[y] - 2 * deep[l];
		}
	} sp;
	int srt[maxn];
	bool cmp(int a, int b) {
		if (sp.ddp[a] == sp.ddp[b]) {
			if (sp.szz[a] == sp.szz[b]) {
				return sp.szzz[a] > sp.szzz[b];
			}
			return sp.szz[a] > sp.szz[b];
		}
		return sp.ddp[a] < sp.ddp[b];
	}
	void main() {
		cin >> C;
		cin >> n;
		for (int i = 1; i < n; i++) {
			int u, v;
			cin >> u >> v;
			deg[u]++, deg[v]++;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		cin >> m;
		if (C == 2) {
			sp.init(1);
			while (m--) {
				int s, t, o1, o2, r;
				cin >> s >> t >> o1 >> o2 >> r;
				if (o1 && o2) {
					cout << sp.dis(s, t) + 1 << '\n';
				} else if (!o1 && !o2) {
					cout << (s == t) << '\n';
				} else {
					cout << 1 << '\n';
				}
			}
			return ;
		}
		if (C == 1) {
			int rt;
			for (int i = 1; i <= n; i++) {
				if (deg[i] == n - 1) rt = i;
			}
			sp.init(rt);
			while (m--) {
				int s, t, o1, o2, r;
				cin >> s >> t >> o1 >> o2 >> r;
				if (s == t) {
					cout << 1 << '\n';
					continue;
				}
				if (r == 1) {
					if (o1 && o2) {
						cout << sp.dis(s, t) + 1 << '\n';
					} else if (!o1 && !o2) {
						cout << (s == t) << '\n';
					} else {
						cout << 1 << '\n';
					}
					continue;
				}
				if (s == rt) {
					if (!o1 && !o2) {
						cout << 1 << '\n';
					} else if (!o1) {
						cout << 2 << '\n';
					} else if (!o2) {
						cout << 2 << '\n';
					} else {
						cout << 4 << '\n';
					}
				} else if (t == rt) {
					if (!o1 && !o2) {
						cout << 1 << '\n';
					} else if (!o1) {
						cout << 2 << '\n';
					} else if (!o2) {
						cout << 2 << '\n';
					} else {
						cout << 4 << '\n';
					}
				} else {
					if (!o1 && !o2) {
						cout << (r > 2) << '\n';
					} else if (!o1) {
						cout << 2 + (r > 2) << '\n';
					} else if (!o2) {
						cout << 2 + (r > 2) << '\n';
					} else {
						cout << 7 + 2 * (r > 2) << '\n';
					}
				}
			}
			return ;
		}
	}
}
