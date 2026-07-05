#include <bits/stdc++.h>
using namespace std;

// Quis ut Deus?

#define For(i, a, b) for (auto i = (a); i <= (b); i++)
#define Rof(i, a, b) for (auto i = (a); i >= (b); i--)
#define sr cin
#define sw cout
#define endl '\n'
using i64 = long long;

vector<int> G[100010];

struct tig {
	vector<tig> og;
	friend bool operator<(tig a, tig b) {
		int n = a.og.size(), m = b.og.size();
		For(i, 0, min(n, m) - 1) if (a.og[i] < b.og[i]) return true;
		return n < m;
	}
	friend bool operator>(tig a, tig b) {
		int n = a.og.size(), m = b.og.size();
		For(i, 0, min(n, m) - 1) if (a.og[i] > b.og[i]) return true;
		return n > m;
	}
	friend bool operator==(tig a, tig b) {
		int n = a.og.size(), m = b.og.size();
		if (n != m) return false;
		For(i, 0, n - 1) if (!(a.og[i] == b.og[i])) return false;
		return true;
	}
} a[2010];

void dfs(int u, int fa) {
	a[u].og.clear();
	for (int v : G[u]) {
		if (v == fa) {
			continue;
		}
		dfs(v, u);
		a[u].og.push_back(a[v]);
	}
	sort(a[u].og.begin(), a[u].og.end());
}

int dep[100010], fa[100010][30];

void xfs(int u, int f) {
	dep[u] = dep[f] + 1;
	fa[u][0] = f;
	For(i, 1, 25) {
		fa[u][i] = fa[fa[u][i - 1]][i - 1];
	}
	for (int v : G[u]) {
		if (v == f) continue;
		xfs(v, u);
	}
}

int lca(int u, int v) {
	if (dep[u] < dep[v]) swap(u, v);
	Rof(i, 25, 0) if (dep[u] >= dep[v] + (1 << i)) u = fa[u][i];
	if (u == v) return u;
	Rof(i, 25, 0) if (fa[u][i] != fa[v][i]) {
		u = fa[u][i];
		v = fa[v][i];
	}
	return fa[u][0];
}

int c, n;

void mika() {
	int q;
	sr >> q;
	xfs(1, 0);
	while (q--) {
		int s, t, o1, o2, r;
		sr >> s >> t >> o1 >> o2 >> r;
		if (o1 == 0 && o2 == 0)
			sw << (s == t) << endl;
		else if (o1 == 1 && o2 == 1)
			sw << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << endl;
		else
			sw << 1 << endl;
	}
}

int dg[100010];

void seia() {
	int q;
	sr >> q;
	int rt = 0;
	For(i, 1, n) if (dg[i] == n - 1) rt = i;
	while (q--) {
		int s, t, o1, o2, r;
		sr >> s >> t >> o1 >> o2 >> r;
		if (s == t) {
			sw << 1 << endl;
			continue;
		}
		if (s != rt && t != rt) {
			if (o1 == 0 && o2 == 0) {
				sw << (3 <= r) << endl;
			} else if (o1 == 1 && o2 == 0) {
				sw << (3 <= r) + (2 <= r) + 1 << endl;
			} else if (o1 == 0 && o2 == 1) {
				sw << (3 <= r) + (2 <= r) + 1 << endl;
			} else {
				if (r == 1) {
					sw << 3 << endl;
				} else if (r == 2) {
					sw << 7 << endl;
				} else {
					sw << 9 << endl;
				}
			}
		} else if (s == rt) {
			if (o1 == 0 && o2 == 0) {
				sw << (2 <= r) << endl;
			} else if (o1 == 1 && o2 == 0) {
				sw << (2 <= r) + 1 << endl;
			} else if (o1 == 0 && o2 == 1) {
				sw << (2 <= r) + 1 << endl;
			} else if (o1 == 1 && o2 == 1) {
				if (r == 1) {
					sw << 2 << endl;
				} else {
					sw << 4 << endl;
				}
			}
		} else {
			if (o1 == 0 && o2 == 0) {
				sw << (2 <= r) << endl;
			} else if (o1 == 1 && o2 == 0) {
				sw << (2 <= r) + 1 << endl;
			} else if (o1 == 0 && o2 == 1) {
				sw << (2 <= r) + 1 << endl;
			} else if (o1 == 1 && o2 == 1) {
				if (r == 1) {
					sw << 2 << endl;
				} else {
					sw << 4 << endl;
				}
			}
		}
	}
}

int main(int argc, char const* argv[]) {
	ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	sr >> c >> n;
	For(i, 1, n - 1) {
		int u, v;
		sr >> u >> v;
		G[u].push_back(v);
		G[v].push_back(u);
		dg[u]++;
		dg[v]++;
	}
	if (c == 1) return seia(), 0;
	if (c == 2) return mika(), 0;
	int q;
	sr >> q;
	while (q--) {
		int s, t, o1, o2, r;
		sr >> s >> t >> o1 >> o2 >> r;
		dfs(s, 0);
		// sw << "xxx" << a[1].og.size() << endl;
		For(i, 1, n) if (a[i] > a[t]) r--;
		r--;
		if (r >= 0) sw << 1 << endl;
		else sw << 0 << endl;
	}
	return 0;
}