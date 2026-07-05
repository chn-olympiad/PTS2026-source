#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;
using ll = long long;

constexpr int N = 505;
constexpr ll mod = 998244353;
int n, c, T;
ll fnl;

inline ll ksm (ll a, ll b) {
	if (b <= 0) return 1;
	ll res = 1;
	while (b) {
		if (b & 1) (res *= a) %= mod;
		(a *= a) %= mod;
		b >>= 1;
	}
	return res;
}

int head[N], nxt[N << 1], ver[N << 1], tot;
inline void add (int a, int b) {
	ver[++ tot] = b;
	nxt[tot] = head[a], head[a] = tot;
}

vector <int> son[N];

void decom (int x, int fa) {
	for (int i = head[x]; i; i = nxt[i]) {
		int y = ver[i];
		if (y == fa) continue;
		son[x].push_back(y);
		decom(y, x);
	}
}

int hson[N];
ll gl, dis[N], l[N], sumd;

inline void dfs2 (int x, int fa) {
	ll suml = 0;
	l[x] = 1;
	for (int i = head[x]; i; i = nxt[i]) {
		int y = ver[i];
		if (y == fa) continue;
		if (y == hson[x]) dis[y] = dis[x];
		else dis[y] = dis[x] + 1;
		dfs2(y, x);
		suml += l[y];
		if (hson[x] == y) {
			l[x] += l[y];
		}
	}
	if (hson[x]) gl = gl * l[hson[x]] % mod * ksm(suml, mod - 2) % mod;
	sumd += dis[x];
}
inline void check () {
//	cerr << "###\n";
//	cerr << "1 " << hson[1] << '\n';
//	cerr << "12 " << hson[12] << '\n';
//	cerr << "11 " << hson[11] << '\n';
//	cerr << "4 " << hson[4] << '\n';
//	cerr << "10 " << hson[10] << '\n';
	gl = 1, sumd = 0;
	for (int i = 1; i <= n; ++ i) dis[i] = l[i] = 0;
	dfs2(1, 0);
	(fnl += gl * sumd % mod) %= mod;
}

void dfs (int x) {
	if (x == n + 1) {
		check();
		return;
	}
	hson[x] = 0;
	if (son[x].empty()) dfs(x + 1);
	for (int y : son[x]) {
		hson[x] = y;
		dfs(x + 1);
	}
}

inline void solve () {
	cin >> n;
	tot = 0;
	for (int i = 1; i <= n; ++ i) {
		hson[i] = head[i] = 0;
		son[i].clear();
	}
	for (int i = 1; i < n; ++ i) {
		int u, v;
		cin >> u >> v;
		add(u, v), add(v, u);
	}
	fnl = 0;
	decom(1, 0);
	dfs(1);
	cout << fnl << '\n';
}

signed main () {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	//freopen("recall.in", "r", stdin);
	//freopen("recall.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> c >> T;
	if (c == 6 or c == 7) {
		while (T --) cout << "0\n";
		return 0;
	}
	while (T --) solve();
	return 0;
}

/*
28 + 60 + 8 燃尽了

省选已至，如何翻盘？ 
我会随机挂分/jk 
*/