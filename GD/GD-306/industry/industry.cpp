#include<bits/stdc++.h>
using namespace std;
const int N = 100010;
int C;
int n, m, rt, rk[N], fd, fa[N][25], dep[N];
vector <int> v[N], v1, v2, v3;
struct tt {
	vector <tt> t;
	int siz;
	int id;
}a[N];
void clean() {
	for (int i = 1; i <= n; i++) {
		a[i].siz = 0;
		a[i].t.clear();
		a[i].id = 0;
	}
}
int check(tt x, tt y) {
	if (x.siz == 0 && y.siz == 0) return 0;
	if (x.siz == 0) return 1;
	if (y.siz == 0) return 2;
	for (int i = 0; i < min(x.siz, y.siz); i++) {
		int bl = check(x.t[i], y.t[i]);
		if (bl != 0) return bl;
	}
	if (x.siz == y.siz) return 0;
	if (x.siz < y.siz) return 1;
	return 2;
}
//0 : = ; 1 : < ; 2 : >
int cmp(tt a, tt b) {
	return check(a, b) == 2;
}
void dfs(int dad, int x) {
	a[x].id = x;
	if (v[x].size() == 1 && dad != 0) {
		tt op;
		op.siz = 0;
		a[x].siz = 1;
		a[x].t.push_back(op);
		a[x].id = x;
		return ;
	}
	for (auto i : v[x]) {
		if (i == dad) continue;
		dfs(x, i);
		a[x].siz++;
		a[x].t.push_back(a[i]);
	}
	sort(a[x].t.begin(), a[x].t.end(), cmp);
}
void dfs1(int dad, int x, int to) {
	if (x == to) {
		fd = 1;
		v1.push_back(x);
		return ;
	}
	for (auto i : v[x]) {
		if (i == dad) continue;
		dfs1(x, i, to);
		if (fd == 1) {
			v1.push_back(x);
			return ;
		}
	}
}
void dfs2(int dad, int x) {
	dep[x] = dep[dad] + 1;
	fa[x][0] = dad;
	for (int i = 1; i <= 20; i++) fa[x][i] = fa[fa[x][i - 1]][i - 1];
	for (auto i : v[x]) {
		if (i == dad) continue;
		dfs2(x, i);
	}
}
int LCA(int x, int y) {
	if (dep[x] < dep[y]) swap(x, y);
	for (int i = 20; i >= 0; i--) {
		if (dep[fa[x][i]] >= dep[y]) x = fa[x][i];
	}
	if (x == y) return x;
	for (int i = 20; i >= 0; i--) {
		if (fa[x][i] != fa[y][i]) {
			x = fa[x][i];
			y = fa[y][i];
		}
	}
	return fa[x][0];
}
void solve2() {
	dfs2(0, 1);
	for (int M = 1; M <= m; M++) {
		int s, t, ox, oy, r;
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		int ll = LCA(s, t);
		int len = dep[s] + dep[t] - 2 * dep[ll];
		int ans = 0;
		if (ox == 0 && oy == 0) {
			if (s == t) ans = 1;
			else ans = 0;
		}else if (ox != oy) {
			ans = 1;
		}else {
			ans = len + 1;
		}
		printf("%lld\n", ans);
	}
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> C;
	cin >> n;
	for (int i = 1, x, y; i < n; i++) {
		scanf("%d%d", &x, &y);
		v[x].push_back(y);
		v[y].push_back(x);
	}
	cin >> m;
	if (C == 2) {
		solve2();
		return 0;
	}
	for (int M = 1; M <= m; M++) {
		int s, t, ox, oy, r;
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		vector <int> i1, j1;
		v1.clear();
		v2.clear();
		v3.clear();
		v2.push_back(s);
		v3.push_back(t);
		fd = 0;
		dfs1(0, s, t);
		if (ox == 0) i1 = v2;
		else i1 = v1;
		if (oy == 0) j1 = v3;
		else j1 = v1;
		int ans = 0;
		for (auto i : i1) {
			rt = i;
			clean();
			dfs(0, rt);
			sort(a + 1, a + 1 + n, cmp);
			int now = 0;
			for (int i = 1; i <= n; i++) {
				if (check(a[i], a[i - 1]) != 0) now = i;
				rk[a[i].id] = now;
			}
			for (auto j : j1) {
				if (rk[j] <= r) ans++;
			}
		}
		printf("%d\n", ans);
	}
}
