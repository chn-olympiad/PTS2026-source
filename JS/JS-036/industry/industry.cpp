// i love ccf
// luogu uid: 995283
// 3147 bytes!

#include<bits/stdc++.h>

using namespace std;

int d[100005];
vector<int> to[100005];
vector<int> rv[15][15];
int tl[15][15][15];
int c, n, m, x;
int ff[15], dep[15];

int query(int s, int t) {
	if (s == x) return t == x ? 1 : 2;
	return t == s ? 1 : (t == x ? 2 : 3);
}

void dfs(int x, int fa, int rt) {
	ff[x] = fa, dep[x] = dep[fa] + 1;
	for (int v: to[x])
		if (v != fa) {
			dfs(v, x, rt);
			for (int p: rv[rt][v]) rv[rt][x].push_back(p);
			rv[rt][x].push_back(v);
		}
}

// 0: unknn
// 1: =
// 2: <
// 3: >

int calc(int a, int b, int c) {
	if (tl[a][b][c]) return tl[a][b][c];
	vector<int> x = rv[a][b], y = rv[a][c];
	sort(x.begin(), x.end(), [a](int joe, int zxq) -> bool {
		return calc(a, joe, zxq) == 3;
	});
	sort(y.begin(), y.end(), [a](int joe, int zxq) -> bool {
		return calc(a, joe, zxq) == 3;
	});
	for (int i = 0; i < min(x.size(), y.size()); i++) {
		int p = calc(a, x[i], y[i]);
		if (p == 2) return tl[a][b][c] = 2;
		if (p == 3) return tl[a][b][c] = 3;
	}
	if (x.size() < y.size()) return tl[a][b][c] = 2;
	if (x.size() > y.size()) return tl[a][b][c] = 3;
	return tl[a][b][c] = 1;
}

int q2(int a, int b) {
	int ans = 1;
	for (int i = 1; i <= n; i++) ans += calc(a, i, b) == 3;
	return ans;
}

signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c >> n;
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		to[u].emplace_back(v);
		to[v].emplace_back(u);
		d[u]++, d[v]++;
	}
	for (int i = 1; i <= n; i++) if (d[i] == n - 1) x = i;
	if (!x) for (int i = 1; i <= n; i++) dfs(i, 0, i);
	cin >> m;
	while (m--) {
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		if (x) {
			int ans = 0;
			vector<int> a, b;
			if (s == t) a.push_back(s);
			else if (s == x or t == x) {
				a.push_back(s);
				a.push_back(t);
			} else {
				a.push_back(s);
				a.push_back(x);
				a.push_back(t);
			}
			b = a;
			if (!ox) a = {s};
			if (!oy) b = {t};
			for (int x: a) for (int y: b) ans += (query(x, y) <= r);
			cout << ans << endl;
		} else {
			vector<int> a, b;
			int ps = s, pt = t;
			while (ps != pt) {
				if (dep[ps] > dep[pt]) swap(ps, pt);
				a.push_back(pt);
				pt = ff[pt];
			}
			a.push_back(pt);
			b = a;
			if (!ox) a = {s};
			if (!oy) b = {t};
			int ans = 0;
			for (int x: a) for (int y: b) ans += (q2(x, y) <= r);
			cout << ans << endl;
		}
	}
	return 0;
}

/*
indu(s)(t)ry in(d)u(s)tr(y) @pst
---------+ \       / |      ------+------   +---+     |
        /   \     /  |            |        /     \    |
       /     \   /   |            |       /       \   |
      /       \ /    |            |      +         +  |
     /         Y     |            |      |         |  |
    /          |     |            |      |         |  |
   /           |     |            |      +      \  +  |
  /            |     |            |       \      \/   |
 /             |     |            |        \     /\   |
+---------     |     +--------    |         +---+  \  +--------

              ---
\ / \ /  |   / O \   __
 X   Y  -+-  |o o|  / O\
/ \  |   |   \ O /  \__/  smallcookie
              ---
*/