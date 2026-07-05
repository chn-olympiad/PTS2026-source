#include <bits/stdc++.h>
using namespace std;
bool be;
const int Nr = 2e2 + 7, Mr = 3e3 + 7;

char str[Nr];

int n, m;

namespace Method1 {
pair<int, int> g[Mr][2];

int f[Mr][2], val[Mr];

inline void solve() {
	if (n == 1) {
		puts("Impossible");
		return;
	}

	for (int i = 1; val[i - 1] <= m; ++i)
		val[i] = val[i - 1] + min(i, n - 1);

	memset(f, 0x3f, sizeof(f)), f[0][0] = 0;

	for (int i = 0; i < m; ++i)
		for (int j = 1; i + val[j] <= m; ++j)
			for (int k = 0; k <= 1; ++k)
				if (f[i][k] + j + 1 < f[i + val[j]][k || j >= n]) {
					f[i + val[j]][k || j >= n] = f[i][k] + j + 1;
					g[i + val[j]][k || j >= n] = make_pair(j, k);
				}

	if (f[m][1] == 0x3f3f3f3f) {
		puts("Impossible");
		return;
	}

	int x = m, y = 1, cnt = 0;

	while (x && cnt <= 100) {
		for (int i = 1; i <= g[x][y].first; ++i)
			putchar('0');

		if (x > val[g[x][y].first])
			putchar('1');

		x -= val[g[x][y].first], y = g[x][y].second;
		++cnt;
	}

	puts("");
}
} // namespace Method1

namespace Method2 {
const int N1 = 5e1 + 7, M1 = 5e2 + 7, B = 67, L = 6e2 + 7;

bitset<M1> f[L][N1][B][2];

int nxt[N1], h[N1], sum[N1];

void dfs(int x, int y, int z, int w, int res) {
	if (!x)
		return;

	for (int j = 0; j < n; ++j)
		for (int k = 0; k < B; ++k)
			for (int l = 0; l <= 1; ++l) {
				if (str[j + 1] == '0') {
					// set 0
					if (j == n - 1) {
						if (k + h[j] < B) {
							if (y == nxt[n] && z == k + h[j] && w == 1 &&
								f[x - 1][j][k][l].test(res - (k + h[j] + sum[nxt[n]]))) {
								dfs(x - 1, j, k, l, res - (k + h[j] + sum[nxt[n]]));
								putchar('0');
								return;
							}
						}
					} else {
						if (k + h[j] < B) {
							if (y == j + 1 && z == k + h[j] && w == l &&
								f[x - 1][j][k][l].test(res - (k + h[j] + sum[j + 1]))) {
								dfs(x - 1, j, k, l, res - (k + h[j] + sum[j + 1]));
								putchar('0');
								return;
							}
						}
					}
					
					// set 1
					int p = j;

					while (p && str[p + 1] != '1')
						p = nxt[p];

					if (str[p + 1] == '1')
						++p;

					if (y == p && z == k && w == l &&
						f[x - 1][j][k][l].test(res - (k + sum[p]))) {
						dfs(x - 1, j, k, l, res - (k + sum[p]));
						putchar('1');
						return;
					}
				} else {
					// set 0
					int p = j;

					while (p && str[p + 1] != '0')
						p = nxt[p];

					if (str[p + 1] == '0')
						++p;

					if (k + h[j] < B && y == p && z == k + h[j] && w == l &&
						f[x - 1][j][k][l].test(res - (k + h[j] + sum[p]))) {
						dfs(x - 1, j, k, l, res - (k + h[j] + sum[p]));
						putchar('0');
						return;
					}
					// set 1

					if (j == n - 1) {
						if (y == nxt[n] && z == k && w == 1 &&
							f[x - 1][j][k][l].test(res - (k + sum[nxt[n]]))) {
							dfs(x - 1, j, k, l, res - (k + sum[nxt[n]]));
							putchar('1');
							return;
						}
					} else {
						if (y == j + 1 && z == k && w == l &&
							f[x - 1][j][k][l].test(res - (k + sum[j + 1]))) {
							dfs(x - 1, j, k, l, res - (k + sum[j + 1]));
							putchar('1');
							return;
						}
					}
				}
			}
}

inline void solve() {
	sum[1] = 1;

	for (int i = 2, j = 0; i <= n; ++i) {
		while (j && str[j + 1] != str[i])
			j = nxt[j];

		if (str[j + 1] == str[i])
			++j;

		sum[i] = sum[nxt[i] = j] + 1;
	}

	h[0] = (str[1] == '1');

	for (int i = 1; i <= n; ++i)
		h[i] = h[nxt[i]] + (str[i + 1] == '1');

	for (int i = 0; i < L; ++i)
		for (int j = 0; j < n; ++j)
			for (int k = 0; k < B; ++k)
				for (int l = 0; l <= 1; ++l)
					f[i][j][k][l].reset();

	f[0][0][0][0].set(0);

	for (int i = 0; i < L; ++i)
		for (int j = 0; j < n; ++j)
			for (int k = 0; k < B; ++k) {
				if (f[i][j][k][1].test(m)) {
					dfs(i, j, k, 1, m), puts("");
					return;
				} else if (i == L - 1)
					continue;

				for (int l = 0; l <= 1; ++l) {
					if (str[j + 1] == '0') {
						// set 0
						if (j == n - 1) {
							if (k + h[j] < B)
								f[i + 1][nxt[n]][k + h[j]][1] |= f[i][j][k][l] << (k + h[j] + sum[nxt[n]]);
						} else {
							if (k + h[j] < B)
								f[i + 1][j + 1][k + h[j]][l] |= f[i][j][k][l] << (k + h[j] + sum[j + 1]);
						}
						
						// set 1
						int p = j;

						while (p && str[p + 1] != '1')
							p = nxt[p];

						if (str[p + 1] == '1')
							++p;

						f[i + 1][p][k][l] |= f[i][j][k][l] << (k + sum[p]);
					} else {
						// set 0
						int p = j;

						while (p && str[p + 1] != '0')
							p = nxt[p];

						if (str[p + 1] == '0')
							++p;

						if (k + h[j] < B)
							f[i + 1][p][k + h[j]][l] |= f[i][j][k][l] << (k + h[j] + sum[p]);
						// set 1

						if (j == n - 1)
							f[i + 1][nxt[n]][k][1] |= f[i][j][k][l] << (k + sum[nxt[n]]);
						else
							f[i + 1][j + 1][k][l] |= f[i][j][k][l] << (k + sum[j + 1]);
					}
				}
			}

	puts("Impossible");
}
} // namespace Method2

namespace Method3 {
const int N1 = 157, M1 = 2e3 + 7, B = 67, L = 3e2 + 7;

bitset<M1> f[L][N1][B][2];

int nxt[N1], h[N1], sum[N1];

void dfs(int x, int y, int z, int w, int res) {
	if (!x)
		return;

	for (int j = 0; j < n; ++j)
		for (int k = 0; k < B; ++k)
			for (int l = 0; l <= 1; ++l) {
				if (str[j + 1] == '0') {
					// set 0
					if (j == n - 1) {
						if (k + h[j] < B) {
							if (y == nxt[n] && z == k + h[j] && w == 1 &&
								f[x - 1][j][k][l].test(res - (k + h[j] + sum[nxt[n]]))) {
								dfs(x - 1, j, k, l, res - (k + h[j] + sum[nxt[n]]));
								putchar('0');
								return;
							}
						}
					} else {
						if (k + h[j] < B) {
							if (y == j + 1 && z == k + h[j] && w == l &&
								f[x - 1][j][k][l].test(res - (k + h[j] + sum[j + 1]))) {
								dfs(x - 1, j, k, l, res - (k + h[j] + sum[j + 1]));
								putchar('0');
								return;
							}
						}
					}
					
					// set 1
					int p = j;

					while (p && str[p + 1] != '1')
						p = nxt[p];

					if (str[p + 1] == '1')
						++p;

					if (y == p && z == k && w == l &&
						f[x - 1][j][k][l].test(res - (k + sum[p]))) {
						dfs(x - 1, j, k, l, res - (k + sum[p]));
						putchar('1');
						return;
					}
				} else {
					// set 0
					int p = j;

					while (p && str[p + 1] != '0')
						p = nxt[p];

					if (str[p + 1] == '0')
						++p;

					if (k + h[j] < B && y == p && z == k + h[j] && w == l &&
						f[x - 1][j][k][l].test(res - (k + h[j] + sum[p]))) {
						dfs(x - 1, j, k, l, res - (k + h[j] + sum[p]));
						putchar('0');
						return;
					}
					// set 1

					if (j == n - 1) {
						if (y == nxt[n] && z == k && w == 1 &&
							f[x - 1][j][k][l].test(res - (k + sum[nxt[n]]))) {
							dfs(x - 1, j, k, l, res - (k + sum[nxt[n]]));
							putchar('1');
							return;
						}
					} else {
						if (y == j + 1 && z == k && w == l &&
							f[x - 1][j][k][l].test(res - (k + sum[j + 1]))) {
							dfs(x - 1, j, k, l, res - (k + sum[j + 1]));
							putchar('1');
							return;
						}
					}
				}
			}
}

inline void solve() {
	sum[1] = 1;

	for (int i = 2, j = 0; i <= n; ++i) {
		while (j && str[j + 1] != str[i])
			j = nxt[j];

		if (str[j + 1] == str[i])
			++j;

		sum[i] = sum[nxt[i] = j] + 1;
	}

	h[0] = (str[1] == '1');

	for (int i = 1; i <= n; ++i)
		h[i] = h[nxt[i]] + (str[i + 1] == '1');

	for (int i = 0; i < L; ++i)
		for (int j = 0; j < n; ++j)
			for (int k = 0; k < B; ++k)
				for (int l = 0; l <= 1; ++l)
					f[i][j][k][l].reset();

	f[0][0][0][0].set(0);

	for (int i = 0; i < L; ++i)
		for (int j = 0; j < n; ++j)
			for (int k = 0; k < B; ++k) {
				if (f[i][j][k][1].test(m)) {
					dfs(i, j, k, 1, m), puts("");
					return;
				} else if (i == L - 1)
					continue;

				for (int l = 0; l <= 1; ++l) {
					if (str[j + 1] == '0') {
						// set 0
						if (j == n - 1) {
							if (k + h[j] < B)
								f[i + 1][nxt[n]][k + h[j]][1] |= f[i][j][k][l] << (k + h[j] + sum[nxt[n]]);
						} else {
							if (k + h[j] < B)
								f[i + 1][j + 1][k + h[j]][l] |= f[i][j][k][l] << (k + h[j] + sum[j + 1]);
						}
						
						// set 1
						int p = j;

						while (p && str[p + 1] != '1')
							p = nxt[p];

						if (str[p + 1] == '1')
							++p;

						f[i + 1][p][k][l] |= f[i][j][k][l] << (k + sum[p]);
					} else {
						// set 0
						int p = j;

						while (p && str[p + 1] != '0')
							p = nxt[p];

						if (str[p + 1] == '0')
							++p;

						if (k + h[j] < B)
							f[i + 1][p][k + h[j]][l] |= f[i][j][k][l] << (k + h[j] + sum[p]);
						// set 1

						if (j == n - 1)
							f[i + 1][nxt[n]][k][1] |= f[i][j][k][l] << (k + sum[nxt[n]]);
						else
							f[i + 1][j + 1][k][l] |= f[i][j][k][l] << (k + sum[j + 1]);
					}
				}
			}

	puts("Impossible");
}
} // namespace Method3

bool ed;

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	// printf("%lf\n", (&be - &ed) / 1024.0 / 1024.0);
	int testid, T;
	scanf("%d%d", &testid, &T);

	while (T--) {
		scanf("%d%d%s", &n, &m, str + 1);

		if (count(str + 1, str + n + 1, '0') == n)
			Method1::solve();
		else if (n <= 50 && m <= 500)
			Method2::solve();
		else
			Method3::solve();
	}

	return 0;
}