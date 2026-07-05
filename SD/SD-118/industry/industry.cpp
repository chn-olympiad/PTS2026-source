#include <bits/stdc++.h>

using namespace std;

typedef long long LL;

#define pb push_back

const int N = 1010;
const int INF = 0x3f3f3f3f;

int C, n, m, cur;
vector<int> G[N];
int a[N][N]; // 1  i > j, 0  i = j, -1  i < j
int d[N], rk[N];
vector<int> p[N], t[N], sz[N];
map<vector<int>, int> mp;

int re() {
	int x = 0, f = 1;
	char c = getchar();
	while(c < '0' || c > '9') {
		if(c == '-') f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9') {
		x = (x << 3) + (x << 1) + (c - 48);
		c = getchar();
	}
	return x * f;
}

int get(int x, int y) {
	if(a[x][y] != INF) return a[x][y];
	vector<int> l = t[x], r = t[y];
	for(int i = 0; i < min(l.size(), r.size()); ++ i)
		if(get(l[i], r[i]) > 0) return a[x][y] = 1;
		else if(get(l[i], r[i]) < 0) return a[x][y] = -1;
	if(l.size() == r.size()) return a[x][y] = 0;
	if(l.size() > r.size()) return a[x][y] = 1;
	return a[x][y] = -1;
}

bool mycmp(int x, int y) { return (get(x, y) > 0); }

void dfs(int u, int fa) {
	if(u != fa && G[u].size() == 1) {
		sz[u].pb(u);
		p[u].push_back(1);
		if(!mp[p[u]]) {
			mp[p[u]] = ++ cur;
			t[cur] = p[u];	
		}
		return ;
	}
	for(int v : G[u]) {
		if(v == fa) continue;
		dfs(v, u);
		for(int x : sz[v]) sz[u].pb(x);
	}
	for(int x : sz[u]) p[u].pb(mp[p[x]]);
	sz[u].pb(u);
	sort(p[u].begin(), p[u].end(), mycmp);
	if(mp[p[u]] == 1) {
		vector<int> g; g.pb(2);
		p[u] = g; mp[g] = ++ cur;
		t[cur] = p[u];
	}
	if(!mp[p[u]]) {
		mp[p[u]] = ++ cur;
		t[cur] = p[u];
	}
}

void solve() {
	n = re();
	int rt = 0;
	for(int i = 1; i < n; ++ i) {
		int u, v;
		u = re(); v = re();
		++ d[u]; ++ d[v];
		if(d[u] > d[rt]) rt = u;
		if(d[v] > d[rt]) rt = v;
	}
	m = re();
	while(m --) {
		int s, t, ox, oy, r;
		s = re(); t = re(); ox = re(); oy = re(); r = re();
		if(s == rt || t == rt) {
			if(ox == 0 && oy == 0) printf("%d\n", r == 1 ? 0 : 1);
			else if(ox == 0 && oy == 1) printf("%d\n", r == 1 ? 1 : 2);
			else if(ox == 1 && oy == 0) printf("%d\n", r == 1 ? 1 : 2);
			else printf("%d\n", r == 1 ? 2 : 4);
		} else {
			if(ox == 0 && oy == 0) printf("%d\n", r > n - 1 ? 1 : 0);
			else if(ox == 0 && oy == 1) {
				int cnt = 1;
				if(r > 1) ++ cnt;
				if(r > n - 1) ++ cnt;
				printf("%d\n", cnt);
			}
			else if(ox == 1 && oy == 0) {
				int cnt = 2;
				if(r > n - 1) ++ cnt;
				printf("%d\n", cnt);
			}
			else {
				int cnt = 3;
				if(r > 1) cnt += 4;
				if(r > n - 1) cnt += 2;
				printf("%d\n", cnt);
			}
		}
	}
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	C = re(); n = re();
	if(C == 1) {
		solve();
		return 0;
	}
	for(int i = 1; i < n; ++ i) {
		int u, v;
		u = re(); v = re();
		G[u].pb(v); G[v].pb(u);
	}
	m = re();
	while(m --) {
		int s, t, ox, oy, r;
		s = re(); t = re(); ox = re(); oy = re(); r = re();
		for(int i = 1; i <= 100; ++ i)
			for(int j = 1; j <= 100; ++ j)
				a[i][j] = (i == j ? 0 : INF);
		a[1][2] = -1; a[2][1] = 1;
		for(int i = 1; i <= n; ++ i) {
			p[i].clear(); sz[i].clear();
		}
		mp.clear(); cur = 0;
		dfs(s, s);
		int e = 1;
		for(int i = 1; i <= n; ++ i)
			if(get(mp[p[t]], mp[p[i]]) < 0) ++ e;
		if(e <= r) printf("1\n");
		else printf("0\n");
	}
	return 0;
}
/*

0
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
2
8 6 0 0 3
7 5 0 0 6




*/
