#include <iostream>
#include <vector>
using namespace std;
const int maxn = 1e5 + 10;
int c, n, q, rt;
int deg[maxn], dep[maxn];
vector<int> vec[maxn];
int fat[maxn][20];
void dfs(int x, int fa) {
	dep[x] = dep[fa] + 1;
	fat[x][0] = fa;
	for (int i = 0; i < vec[x].size(); i++) {
		int v = vec[x][i];
		if (v == fa) continue;
		dfs(v, x);
	}
}
int getlca(int x, int y) {
	if (dep[x] < dep[y]) swap(x, y);
	for (int i = 19; i >= 0; i--) {
		if (dep[fat[x][i]] >= dep[y]) x = fat[x][i];
	}
	if (x == y) return x;
	for (int i = 19; i >= 0; i--) {
		if (fat[x][i] != fat[y][i]) x = fat[x][i], y = fat[y][i];
	}
	return fat[x][0];
}
int dis(int x, int y) {
	return dep[x] + dep[y] - 2 * dep[getlca(x, y)];
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	scanf("%d%d", &c, &n);
	for (int i = 1; i < n; i++) {
		int u, v;
		scanf("%d%d", &u, &v);
		deg[u]++, deg[v]++;
		vec[u].push_back(v);
		vec[v].push_back(u);
	}
	if (c == 2) {
		dfs(1, 0);
		for (int i = 1; i < 20; i++) {
			for (int j = 1; j <= n; j++) {
				fat[j][i] = fat[fat[j][i - 1]][i - 1];
			}
		}
		scanf("%d", &q);
		while (q--) {
			int s, t, ox, oy, r;
			scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			if (ox == 0 && oy == 0) {
				if (s == t) puts("1");
				else puts("0");
			} else if (ox + oy == 1) {
				puts("1");
			} else {
				printf("%d\n", dis(s, t) + 1);
			}
		}
		return 0;
	}
	for (int i = 1; i <= n; i++) {
		if (deg[i] == n - 1) rt = i;
	}
	scanf("%d", &q);
	while (q--) {
		int s, t, ox, oy, r, cnt = 0;
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		if (ox == 0 && oy == 0) {
			if (s != rt) {
				if (t == s) cnt += (r >= 1);
				else if (t == rt) cnt += (r >= 2);
				else cnt += (r >= 3);
			} else {
				if (t == rt) cnt += (r >= 1);
				else cnt += (r >= 2);
			}
		} else if (ox == 0 && oy == 1) {
			if (s != rt) {
				if (t == s) cnt += (r >= 1);
				else if (t == rt) cnt += (r >= 1), cnt += (r >= 2);
				else cnt += (r >= 1), cnt += (r >= 2), cnt += (r >= 3);
			} else {
				if (t == rt) cnt += (r >= 1);
				else cnt += (r >= 1), cnt += (r >= 2);
			}
		} else if (ox == 1 && oy == 0) {
			if (s == t) cnt += (r >= 1);
			else if (s != rt && t == rt) {
				cnt += (r >= 1), cnt += (r >= 2);
			} else if (s == rt && t != rt) {
				cnt += (r >= 1), cnt += (r >= 2);
			} else {
				cnt += (r >= 1), cnt += (r >= 2), cnt += (r >= 3);
			}
		} else {
			if (s == t) cnt += (r >= 1);
			else if (s != rt && t == rt) {
				cnt += 2 * (r >= 1), cnt += 2 * (r >= 2);
			} else if (s == rt && t != rt) {
				cnt += 2 * (r >= 1), cnt += 2 * (r >= 2);
			} else {
				cnt += 3 * (r >= 1), cnt += 4 * (r >= 2), cnt += 2 * (r >= 3);
			}
		}
		printf("%d\n", cnt);
	}
	return 0;
}
