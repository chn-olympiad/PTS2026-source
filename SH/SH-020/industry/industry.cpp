#include <bits/stdc++.h>
using namespace std;

inline int read() {
	int res = 0;
	char ch = getchar();
	while (ch < '0' || ch > '9') ch = getchar();
	while (ch >= '0' && ch <= '9') res = (res << 3) + (res << 1) + (ch ^ 48), ch = getchar();
	return res;
}

#define endl '\n'

const int N = 2e5 + 10;
int c, n, m;
int s, t, ox, oy, r;
inline void rq() {
	s = read(), t = read(), ox = read(), oy = read(), r = read();
}
vector<int> to[N];
namespace A {
	int rt;
	inline void init() {
		for (int i = 1; i <= n; ++i)
			if (to[i].size() == n - 1) {
				rt = i;
				break;
			}
	}
	inline int cal(int u, int v) {
		if (u == v) return 1;
		if (u != rt) {
			if (v == rt) return 2;
			else return 3;
		} else return 2;
	}
	inline void solve() {
		vector<int> x, y;
		if (ox == 0) x.push_back(s);
		else {
			if (s != rt) x.push_back(s);
			if (t != rt) x.push_back(t);
			x.push_back(rt);
		}
		if (oy == 0) y.push_back(t);
		else {
			if (s != rt) y.push_back(s);
			if (t != rt) y.push_back(t);
			y.push_back(rt);
		}
		int ans = 0;
		for (int xi : x)
			for (int yi : y)
				ans += cal(xi, yi) <= r;
		cout << ans << endl;
	}
}
namespace B {
	inline void init() {

	}
	inline void solve() {

	}
}
namespace C {
	const int N = 2005;
	int fa[N], in[N], rk[N][N];
	int sz[N], node, p[N], np, cur;
	map<int, int> ch[N];
	vector<int> v[N];
	#define iter map<int, int> :: iterator
	inline void dfs(int u) {
		for (int v : to[u]) {
			if (v == fa[u]) continue;
			fa[v] = u, dfs(v);
		}
		in[u] = to[u].size() - (fa[u] != 0);
	}
	inline void insert(int x) {
		int u = 0;
		for (int i = 1; i <= np; ++i) {
			if (!ch[u].count(p[i]))
				ch[u][p[i]] = ++node;
			++sz[u = ch[u][p[i]]];
		}
		v[u].push_back(x);
	}
	inline vector<int> mn() {
		int u = 0, res;
		vector<pair<int, iter>> ers;
		vector<int> vis;
		while (true) {
			if (v[u].size()) {
				res = u;
				break;
			}
			iter it = ch[u].begin();
			while (true) {
				if (sz[it -> second]) {
					u = it -> second;
					break;
				} else {
					ers.push_back({u, it});
					it = next(it);
				}
			}
			vis.push_back(u);
		}
		reverse(ers.begin(), ers.end());
		for (pair<int, iter> p : ers)
			ch[p.first].erase(p.second);
		vector<int> vec;
		vec.swap(v[res]);
		for (int u : vis) sz[u] -= vec.size();
		return vec;
	}
	inline void sett(int *rk, int u, int x) {
		rk[u] = x;
		if (fa[u] && --in[fa[u]] == 0) {
			u = fa[u], np = 0;
			for (int v : to[u]) {
				if (v == fa[u]) continue;
				p[++np] = -rk[v];
			}
			sort(p + 1, p + np + 1, greater<int>());
			insert(u);
		}
	}
	inline void sett(int *rk, vector<int> v) {
		for (int u : v) sett(rk, u, cur - v.size() + 1);
		cur -= v.size();
	}
	inline void init(int r) {
		for (int i = 0; i <= node; ++i) ch[i].clear();
		fa[r] = 0, dfs(r), node = 0, cur = n;
		vector<int> vec;
		for (int i = 1; i <= n; ++i)
			if (in[i] == 0) vec.push_back(i);
		sett(rk[r], vec);
		while (cur > 0) sett(rk[r], mn());
		// cout << r << " : ";
		// for (int i = 1; i <= n; ++i) cout << rk[r][i] << " ";
		// cout << endl;
	}
	inline void init() {
		for (int i = 1; i <= n; ++i) init(i);
	}
	inline void solve() {
		cout << (rk[s][t] <= r) << endl;
	}
}

signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	c = read(), n = read();
	for (int i = 1, u, v; i < n; ++i) {
		u = read(), v = read();
		to[u].push_back(v);
		to[v].push_back(u);
	}
	m = read();
	if (c == 1) A :: init();
	else if (c <= 4) B :: init();
	else if (c <= 8) C :: init();
	while (m--) {
		rq();
		if (c == 1) A :: solve();
		else if (c <= 4) B :: solve();
		else if (c <= 8) C :: solve();
	}
	return 0;
}