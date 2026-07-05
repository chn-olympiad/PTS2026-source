#include <bits/stdc++.h>

using namespace std;

const int N = 1e5 + 10;
const int INF = 1 << 30;

int exam, n, m;
vector<int> edges[N];
vector<vector<int>> v;

void dfs(int x, int fa) {
	v[x - 1].clear();
	for (auto y : edges[x])
		if (y != fa) {
			dfs(y, x);
			for (auto z : v[y - 1])
				v[x - 1].push_back(z);
			v[x - 1].push_back(y);
		}
	sort(v[x - 1].begin(), v[x - 1].end(), greater<int>());
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	scanf("%d%d", &exam, &n);
	for (int i = 1; i < n; i++) {
		int x, y;
		scanf("%d%d", &x, &y);
		edges[x].push_back(y);
		edges[y].push_back(x);
	}
	scanf("%d", &m);
	v.resize(n);
	for (; m--; ) {
		int s, t, ox, oy, r;
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		if (!ox && !oy) {
			dfs(s, 0);
			for (int i = 0; i < n; i++) if (v[i].empty()) v[i].push_back(-INF);
			vector<int> tmp = v[t - 1];
			sort(v.begin(), v.end());
			int pos = upper_bound(v.begin(), v.end(), tmp) - v.begin();
			pos = n - pos + 1;
			if (pos <= r) printf("1\n");
			else printf("0\n");
			continue;
		}
		printf("0\n");
	}
	return 0;
}