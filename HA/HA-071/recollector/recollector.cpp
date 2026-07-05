#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int N = 5000, M = 998244353;

int n;
vector<int> t[N+5];

inline int qpow(int a, int b)
{
	int ret = 1;
	for (; b; b >>= 1, a = 1ll * a * a % M) if (b & 1) ret = 1ll *ret * a % M;
	return ret;
}

ll g1[N+5][N+5], g2[N+5][N+5];
ll f[N+5][N+5], ed[N+5];
int siz[N+5], maxdep[N+5];

ll ans;

void dfs(int u, int p)
{
	siz[u] = 1;
	bool flag = 0;
	for (auto v : t[u]) {
		if (v != p) {
			flag = 1;
			dfs(v, u);
			siz[u] += siz[v];
			maxdep[u] = max(maxdep[u], maxdep[v]);
		}
	}

	for (int i = 0; i < t[u].size(); i++) if (t[u][i] == p) t[u].erase(t[u].begin() + i);

	maxdep[u]++;
	//printf("maxdep%d: %d\n", u, maxdep[u]);

	for (int i = 0; i <= maxdep[u]; i++) f[u][i] = 0;

	if (!flag) {
		f[u][1] = 1;
		return ;
	}

	g1[0][0] = 1;
	for (int i = 1; i <= t[u].size(); i++) {
		int v = t[u][i - 1];
		//printf("v=%d\n", v);

		for (int x = 0; x <= siz[u]; x++) {
			g1[i][x] = 0;
			for (int l = 0; l <= maxdep[v] && l <= x; l++) {
				(g1[i][x] += 1ll * g1[i - 1][x - l] * f[v][l]) % M;
				//printf("(%d %d) <-- (%d %d)%d %d v=%d\n", i, x, i-1, x-l, g1[i - 1][x - l], f[v][l], v);
			}
		}
	}

//	for (int i = 0; i <= siz[u]; i++) printf("%d ", g1[t[u].size() + 1][i]);
//	puts("");

	g2[t[u].size()][0] = 1;
	for (int i = t[u].size() - 1; i >= 0; i--) {
		int v = t[u][i];
		for (int x = 0; x <= siz[u]; x++) {
			g2[i][x] = 0;
			for (int l = 0; l <= maxdep[v] && l <= x; l++) {
				(g2[i][x] += 1ll * g2[i + 1][x - l] * f[v][l]) % M;
			}
		}
	}
	
	for (int i = 0; i < t[u].size(); i++) {
		int v = t[u][i];
		ed[i] = 0;
		for (int x = 1; x <= maxdep[v]; x++) {
			for (int a = 1; a <= siz[u]; a++) {
				for (int b = 1; b <= siz[u]; b++) {
					ed[i] += 1ll * f[v][x] * g1[i][a] % M * g2[i + 1][b] % M * x % M * qpow(x + a + b, M - 2);
					ed[i] %= M;
				}
			}
		}
	}

	for (int l = 1; l <= maxdep[u]; l++) {
		for (int i = 0; i < t[u].size(); i++) {
			int v = t[u][i];
			(f[u][l] += 1ll * ed[i] * f[v][l - 1]) %= M;
		}
	}

	for (int i = 0; i < t[u].size(); i++) (ans += 1ll * ed[i] * siz[t[u][i]]) %= M;

//	printf("vertex %d: ", u);
//	for (int i = 1; i <= siz[u]; i++) printf("%d ", f[u][i]);
//	for (int i = 0; i < t[u].size(); i++) printf("%d ", ed[i]);
//	puts("");
}

int main(void)
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	int cid, test;
	scanf("%d %d", &cid, &test);
	while (test--) {
		scanf("%d", &n);

		for (int i = 1; i <= n; i++) t[i].clear();

		bool flag = 1;
		for (int i = 1; i < n; i++) {
			int u, v;
			scanf("%d %d", &u, &v);
			t[u].push_back(v);
			t[v].push_back(u);
			if (v != u + 1) flag = 0;
		}

		if (flag) { puts("0"); continue; }

		dfs(1, 0);

		printf("%lld\n", ans);
	}

	fclose(stdin);
	fclose(stdout);
	return 0;
}

