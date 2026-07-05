#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int C;
int n, m;
int deg[N];
vector<int>v[N];
int ans[N];

struct Node {
	int l, r;
	int mx, cnt, tg;
} e[N << 2];
#define l(i) e[i].l
#define r(i) e[i].r
#define mx(i) e[i].mx
#define cnt(i) e[i].cnt
#define tg(i) e[i].tg
#define lc (p << 1)
#define rc (lc | 1)
void push_up(int p) {
	mx(p) = max(mx(lc), mx(rc));
	cnt(p) = (mx(p) == mx(lc)) * cnt(lc) + (mx(p) == mx(rc)) * cnt(rc);
}
void build(int p, int l, int r) {
	l(p) = l, r(p) = r;
	if (l == r) return cnt(p) = 1, void();
	int mid = (l + r) >> 1;
	build(lc, l, mid);
	build(rc, mid + 1, r);
	push_up(p);
}
void tag_down(int p, int x) {
	mx(p) += x;
	tg(p) += x;
}
void push_down(int p) {
	if (tg(p)) {
		tag_down(lc, tg(p));
		tag_down(rc, tg(p));
		tg(p) = 0;
	}
}
void update(int p, int l, int r, int x) {
	if (l > r || l > r(p) || l(p) > r) return;
	if (l <= l(p) && r(p) <= r) return tag_down(p, x);
	push_down(p);
	update(lc, l, r, x), update(rc, l, r, x);
	push_up(p);
}

int dep[N], son[N], siz[N], f[N], top[N];
void dfs1(int x, int fa) {
	dep[x] = dep[fa] + 1;
	siz[x] = 1;
	f[x] = fa;
	for (int y : v[x]) {
		if (y == fa) continue;
		dfs1(y, x);
		siz[x] += siz[y];
		if (siz[y] > siz[son[x]]) son[x] = y;
	}
}
int dfn[N], tim;
void dfs2(int x, int t) {
	top[x] = t;
	dfn[x] = ++tim;
	if (!son[x]) return;
	dfs2(son[x], t);
	for (int y : v[x])
		if (y != f[x] && y != son[x])
			dfs2(y, y);
}
void update(int x, int y, int r) {
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) swap(x, y);
		update(1, dfn[top[x]], dfn[x], r);
		x = f[top[x]];
	}
	if (dfn[x] > dfn[y]) swap(x, y);
	update(1, dfn[x], dfn[y], r);
}
int LCA(int x, int y) {
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) swap(x, y);
		x = f[top[x]];
	}
	return dep[x] < dep[y] ? x : y;
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> C;
	cin >> n;
	for (int i = 1; i < n; i++) {
		int x, y;
		cin >> x >> y;
		v[x].push_back(y);
		v[y].push_back(x);
		++deg[x], ++deg[y];
	}
	if (C == 1) {
		int rt = 0;
		for (int i = 1; i <= n; i++)
			if (deg[i] == n - 1) rt = i;
		cin >> m;
		while (m--) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			r = min(r, 3);
			vector<int>vx, vy;
			if (ox == 0) vx.push_back(s);
			else {
				vx.push_back(s);
				if (s ^ t) vx.push_back(t);
				if (s != rt && t != rt) vx.push_back(rt);
			}
			if (oy == 0) vy.push_back(t);
			else {
				vy.push_back(s);
				if (s ^ t) vy.push_back(t);
				if (s != rt && t != rt) vy.push_back(rt);
			}
			for (int x : vx)
				for (int y : vy) {
					if (x == rt) {
						if (y == rt) ++ans[1];
						else ++ans[2];
					}
					else {
						if (y == x) ++ans[1];
						else if (y == rt) ++ans[2];
						else ++ans[3];
					}
				}
			ans[2] += ans[1], ans[3] += ans[2];
			cout << ans[r] << '\n';
			ans[1] = ans[2] = ans[3] = 0;
		}
	}
	else if (C == 2) {
		dfs1(1, 0);
		dfs2(1, 1);
		build(1, 1, n);
		cin >> m;
		while (m--) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if (ox) update(s, t, 1);
			else update(s, s, 1);
			
			if (oy) update(s, t, 1);
			else update(t, t, 1);
			
			if (mx(1) == 2) cout << cnt(1) << '\n';
			else cout << "0\n";
			
			if (ox) update(s, t, -1);
			else update(s, s, -1);
			
			if (oy) update(s, t, -1);
			else update(t, t, -1);
		}
	}
	else {
		dfs1(1, 0);
		dfs2(1, 1);
		cin >> m;
		while (m--) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			int sn = son[s];
			if (n - siz[s] > siz[son[s]]) sn = f[s];
			if (t == sn) cout << "1\n";
			else cout << "0\n";
		}
	}
	return 0;
}
