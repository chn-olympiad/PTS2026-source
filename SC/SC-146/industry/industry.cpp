#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

constexpr int N = 1e5 + 5;
int c, n, m;
int s, t, ox, oy, r;

int head[N], nxt[N << 1], ver[N << 1], tot;
inline void add (int a, int b) {
	ver[++ tot] = b;
	nxt[tot] = head[a], head[a] = tot;
}

int fath[N], dis[N];
void dfs (int x, int fa) {
	fath[x] = fa;
	for (int i = head[x]; i; i = nxt[i]) {
		int y = ver[i];
		if (y == fa) continue;
		dis[y] = dis[x] + 1;
		dfs(y, x);
	}
}

//int hx;
//inline void solve1 () {
//	vector <int> v;
//	for (int i = 1; i <= n; ++ i) {
//		if (nxt[head[i]]) {
//			hx = i;
//		} else {
//			v.push_back(i);
//		}
//	}
//	dfs(s, 0);
//	int rt = (ox ? t : s);
//	while (rt) {
//		
//		rt = fath[rt];
//	}
//}

inline void solve2 () {
	dfs(s, 0);
	int sum = dis[t] + 1;
	if (ox and oy) {
		cout << sum << '\n';
	} else if (ox and !oy) {
		cout << 1 << '\n';
	} else if (!ox and oy) {
		cout << 1 << '\n';
	} else if (!ox and !oy) {
		cout << 0 << '\n'; 
	}
}

int main () {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c >> n;
	for (int i = 1; i < n; ++ i) {
		int u, v;
		cin >> u >> v;
		add(u, v), add(v, u);
	}
	cin >> m;
	while (m --) {
		cin >> s >> t >> ox >> oy >> r;
//		if (c == 1) solve1();
		if (c == 2) solve2();
		else {
			if (s == t) cout << "1\n";
			else cout << "0\n";
		}
	}
	return 0;
}