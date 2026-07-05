#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 10;
map<tuple<int, int, int, int>, bool> mp;
vector<int> vec[N];
int fa[N], siz[N], son[N], top[N], dep[N], stpos[N], dfn[N], dfncnt;
struct Node {
	int u, f;
};
inline bool operator>(Node a, Node b);
inline void Pre(Node a) {
	for (int i = 0; i < vec[a.u].size(); i++)
		if (vec[a.u][i] == a.f && i >= stpos[a.u]) { swap(vec[a.u][i], vec[a.u].back()); break; }
	int ns = (vec[a.u].back() == a.f) ? vec[a.u].size() - 1 : vec[a.u].size();
	if (stpos[a.u] >= ns) return;
	stpos[a.u] = ns;
	sort(vec[a.u].begin(), vec[a.u].begin() + ns, [&](int x, int y) { return Node{x, a.u} > Node{y, a.u}; });
}
inline bool operator>(Node a, Node b) {
	if (mp.count({a.u, a.f, b.u, b.f})) return mp[{a.u, a.f, b.u, b.f}];
	bool &res = mp[{a.u, a.f, b.u, b.f}];
	Pre(a), Pre(b);
	vector<int> ta, tb;
	for (int v : vec[a.u])
		if (v != a.f) ta.push_back(v);
	for (int v : vec[b.u])
		if (v != b.f) tb.push_back(v);
	// cerr << a.u << ' ' << b.u << ' ' << ta.size() << ' ' << tb.size() << endl;
	for (int i = 0; i < min(ta.size(), tb.size()); i++) {
		// cerr << "find cur cmp:"<< ta[i] << ' ' << a.u << ' ' << tb[i] << ' ' << b.u << endl;
		if (Node{ta[i], a.u} > Node{tb[i], b.u}) return res = 1;
		if (Node{tb[i], b.u} > Node{ta[i], a.u}) return res = 0;
	}
	// cerr << "to there:" << ta.size() << ' ' << tb.size() << endl;
	return res = (ta.size() > tb.size());
}
void dfs(int u) {
	siz[u] = 1;
	for (int v : vec[u])
		if (v != fa[u]) {
			fa[v] = u, dep[v] = dep[u] + 1, dfs(v), siz[u] += siz[v];
			if (siz[v] > siz[son[u]]) son[u] = v;
		}
}
inline int lca(int u, int v) {
	while (top[u] != top[v]) dep[top[u]] > dep[top[v]] ? u = fa[top[u]] : v = fa[top[v]];
	return dep[u] < dep[v] ? u : v; 
}
inline int dist(int u, int v) { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
inline bool countain(int u, int v) { return dfn[u] <= dfn[v] && dfn[v] < dfn[u] + siz[u]; }
void dfs2(int u) {
	dfn[u] = ++dfncnt;
	if (son[u]) top[son[u]] = top[u], dfs2(son[u]);
	for (int v : vec[u])
		if (v != fa[u] && v != son[u]) top[v] = v, dfs2(v);
}
int qt, qft, pr;
void dpx(int u, int f) {
	if (!pr) return;
	if (u == qt) return;
	if (f) {
		if (!(Node{u, f} > Node{qt, qft})) return;
	}
	--pr;
	if (!pr) return;
	for (int v : vec[u])
		if (v != f) dpx(v, u);
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	int c, n;
	cin >> c >> n;
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v, vec[u].push_back(v), vec[v].push_back(u);
	}
	dfs(1), dfs2(top[1] = 1);
	// cerr << "test:" << (Node{1, 0} > Node{2, 0}) << ' ' << (Node{2, 0} > Node{1, 0}) << endl;
	// return 0;
	int q;
	cin >> q;
	if (c == 2) {
		for (int i = 1; i <= q; i++) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			int ans = 0;
			if (ox == 0) ans = oy || (s == t);
			else if (oy == 0) ans = 1;
			else ans = dist(s, t) + 1;
			cout << ans << '\n';
		}
	} else {
		// q = min(q, 1);
		for (int i = 1; i <= q; i++) {
			int s, t, ox, oy, r, qwq = 1;
			cin >> s >> t >> ox >> oy >> r;
			pr = r;
			// fa[s] = 0, dfs(s);
			// qt = t, qft = fa[t];
			qt = t, qft = -1;
			if (s == t) qft = 0;
			else if (countain(s, t)) qft = fa[t];
			else for (int v : vec[t]) { if (v != fa[t] && countain(v, s)) qft = v; }
			if (qft == -1) qft = fa[t];
			// cerr << "find qt, qft:" << qt << ' ' << qft << endl;
			dpx(s, 0);
			// fa[s] = 0, dfs(s);
			// for (int i = 1; i <= n; i++)
			// 	if (i != t) qwq += Node{i, fa[i]} > Node{t, fa[t]};
			// cerr << "find qwq:" << qwq << endl;
			cout << (pr > 0) << '\n';
		}
	}
	return 0;
}
/*

0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

0 3
1 2
2 3
*/