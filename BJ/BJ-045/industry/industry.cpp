#include <bits/stdc++.h>
using namespace std;
#define MAXN 1000005
int C, n, d[MAXN], anc[MAXN][20], dep[MAXN];
vector<int> e[MAXN];
void dfs(int u, int fa) {
	anc[u][0] = fa;
	for (int i = 0; anc[u][i]; i++) {
		anc[u][i + 1] = anc[anc[u][i]][i];
	}
	dep[u] = dep[fa] + 1;
	for (int v : e[u]) {
		if (v == fa) {
			continue;
		}
		dfs(v, u);
	}
}
int LCA(int x, int y) {
	if (dep[x] < dep[y]) swap(x, y);
	for (int i = 19; ~i; i--) {
		if (dep[anc[x][i]] >= dep[y]) {
			x = anc[x][i];
		}
	}
	if (x == y) return x;
	for (int i = 19; ~i; i--) {
		if (anc[x][i] != anc[y][i]) {
			x = anc[x][i];
			y = anc[y][i];
		}
	}
	return anc[x][0];
}
int dis(int x, int y) {
	return dep[x] + dep[y] - dep[LCA(x, y)] * 2 + 1;
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> C >> n;
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
		d[u]++;
		d[v]++;
	}
	int maxd = 0, maxi = 0;
	for (int i = 1; i <= n; i++) {
		if (d[i] > maxd) {
			maxi = i;
			maxd = max(maxd, d[i]);
		}
		d[i]--;
	}
	dfs(1, 0);
	int m, s, t, o1, o2, r;
	cin >> m;
	while (m--) {
		cin >> s >> t >> o1 >> o2 >> r;
		if (maxd == n - 1 && r >= 2) {
			int ans = (o1 ? dis(s, t) : 1) * (o2 ? dis(s, t) : 1);
			if (r == 2) {
				if (o1 == 0 || o2 == 0) {
					if (s != maxi && t != maxi) {
						ans--;
					}
				} else {
					if (s != maxi && t != maxi) {
						ans -= 2;
					}
				}
			}
			cout << ans << endl;
		} else if (r == 1) {
			int ans = -1;
			if (o1 == 0 && o2 == 0) {
				if (s == t) {
					ans = 1;
				} else {
					ans = 0;
				}
			} else if (o1 == 0 && o2 == 1) {
				ans = 1;
			} else if (o1 == 1 && o2 == 0) {
				ans = 1;
			} else {
				ans = dis(s, t);
			}
			cout << ans << '\n';
		} else if (r == n) {
			cout << (o1 ? dis(s, t) : 1) * (o2 ? dis(s, t) : 1) << endl;
		} else {
			cout << rand() % ((o1 ? dis(s, t) : 1) * (o2 ? dis(s, t) : 1) + 1) << endl;
		}
	}
	cout.flush();
	return 0;
}

/*

这个题很 To the Infinity。但是问的是什么依托石？
这个题很树哈希但是不会。

交互；伪交互的传统；大 DS

0:25 想出 T1，有趣
1:10 写完，过样例
1:20 拍出一个 corner，修了
1:30 大概过拍了
1:50 想出 k=3 做法，不会证，大概是 40pts，正确性不会证，但是感觉很对，有可能能获得额外分数的 25%？要是这个 55 分能拿到再在 T3 打个暴力就可以光荣下播
2:40 很好写，写完，好像只能通过 k=3 的。好像假完了。
3:25 想出一个可以 flip 四元环的方法，不会证，大概是对的。
3:50 假了。
4:00 开始打 T4 暴力，为啥一大陀的暴力只有 8 分，LCA 板子才给 4 分？
4:30 打完了 4pts
4:45 打完了 8pts

*/
