#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
typedef long long ll;

const int M = 20 + 10;
const int N	= 50000 + 10;
int G[M][M], b[M], g[M][M], maxn;
struct node {
	int tot;
	int s[M];
} d[N];
int n, m, k, p, cnt;
bool use[M], ans[M];

bool cmp(node x, node y) {
	return x.tot > y.tot;
}

void init(int c, int t) {
	return ;
}

void dfs(int step, int lst) {
	if (step > k) {
		cnt ++;
		for (int i = 1; i <= k; i ++) d[cnt].s[i] = b[i];
		int sum1 = 0, sum2 = 0;
		for (int i = 1; i <= k; i ++) {
			for (int j = i + 1; j <= k; j ++) {
				if (G[b[i]][b[j]]) sum1 ++;
				else sum2 ++;
			}
		}
		d[cnt].tot = sum2 - sum1;
		return ;
	}
	for (int i = lst + 1; i <= n; i ++) {
		b[step] = i;
		dfs(step + 1, i);
		b[step] = 0;
	}
}

void collect(int step) {
	if (step > cnt) {
		for (int i = 1; i <= n; i ++) 
			for (int j = 1; j <= n; j ++) 
				g[i][j] = G[i][j];
		for (int i = 1; i <= cnt; i ++) {
			if (!use[i]) continue ;
			for (int l = 1; l <= k; l ++) {
				for (int r = l + 1; r <= k; r ++) {
					g[d[i].s[l]][d[i].s[r]] ^= 1;
				}
			}
		}
		int sum = 0;
		for (int i = 1; i <= n; i ++) 
			for (int j = i + 1; j <= n; j ++) 
				sum += g[i][j];
		if (sum > maxn) {
			for (int i = 1; i <= cnt; i ++) ans[i] = use[i];
		}
		maxn = max(maxn, sum);
		return ;
	}
	use[step] = 1; collect(step + 1);
	use[step] = 0; collect(step + 1);
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	memset(G, 0, sizeof(G));
	for (int i = 0; i < m; i ++) {
		G[u[i]][v[i]] = G[v[i]][u[i]] = 1;
	}
	dfs(1, 0);
	maxn = 0; memset(ans, 0, sizeof(ans));
	collect(1);
	report(maxn);
	for (int i = 1; i <= cnt; i ++) {
		if (!ans[i]) continue ;
		vector < int > mf;
		for (int j = 1; j <= k; j ++) mf.push_back(d[i].s[j]);
		invert(mf);
	}
	for (int i = 1; i <= cnt; i ++) {
		d[i].tot = 0;
		for (int j = 1; j <= k; j ++) 
			d[i].s[i] = 0;
	}
	cnt = 0;
}
