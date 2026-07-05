#include <stdio.h>
#include <iostream>
#include <memory.h>

constexpr int MOD = 998244353;
constexpr int N = 5010;
int inv[N];
int n;
int head[N];
int to[N * 2];
int nxt[N * 2];
int f[N][N];
int maxlen[N];
int minlen[N];
int siz[N];
int ans;
int tmp[N][2][N];

void add(const int i, const int u, const int v)
{
	to[i] = v;
	nxt[i] = head[u];
	head[u] = i;
}

void mod_add(const long long x, int &y)
{
	y = (x + y) % MOD;
}

void chmin(const int x, int &y)
{
	if (x < y)
		y = x;
}

void chmax(const int x, int &y)
{
	if (x > y)
		y = x;
}

void mul(const int x, int &y)
{
	y = (long long)x * y % MOD;
}

int pow(int x, int y)
{
	int res = 1;
	while (y) {
		if (y & 1)
			mul(x, res);
		y >>= 1;
		mul(x, x);
	}
	return res;
}

void dfs(const int i, const int in)
{
//	std::cerr << i << "b\n";
	siz[i] = 0;
	static int g[N];
	minlen[i] = n;
	maxlen[i] = 0;
	int summin = 0;
	int summax = 0;
	int flg = 0;
	tmp[i][flg][0] = 1;
//	if (i == 2)
//		std::cerr << "\n";
	for (int j = head[i]; j; j = nxt[j]) {
		if (j == (in ^ 1))
			continue;
		const int u = to[j];
		dfs(u, j);
//		if (i == 4 && u == 19)
//			std::cerr << "G\n";
		memset(tmp[i][flg^1] + summin + minlen[u], 0, (summax + maxlen[u] - summin - minlen[u] + 1) * sizeof(int));
		for (int a = summin; a <= summax; ++a)
			for (int b = minlen[u]; b <= maxlen[u]; ++b)
				mod_add((long long)tmp[i][flg][a] * f[u][b], tmp[i][flg^1][a + b]);
//		if (i == 4) {
//			std::cerr << "F" << i << ' ' << u << ' ';
//			for (int a = summin + minlen[u]; a <= summax + maxlen[u]; ++a)
//				std::cerr << tmp[i][flg ^ 1][a] << ' ';
//			std::cerr << '\n';
//		}
		flg ^= 1;
		summin += minlen[u];
		summax += maxlen[u];
		chmin(minlen[u], minlen[i]);
		chmax(maxlen[u], maxlen[i]);
		siz[i] += siz[u];
	}
	if (siz[i] == 0) {
		siz[i] = 1;
		minlen[i] = 1;
		maxlen[i] = 1;
		f[i][1] = 1;
		return;
	}
//	if (i == 4) {
//		std::cerr << "e" << minlen[i] << ' ' << maxlen[i] << ' ' << summin << ' ' << summax << '\n';
//		for (int j = summin; j <= summax; ++j)
//			std::cerr << tmp[i][flg][j] << ' ';
//		std::cerr << '\n';
//	}
	++minlen[i];
	++maxlen[i];
	memset(f[i] + minlen[i], 0, (maxlen[i] - minlen[i] + 1) * sizeof(int));
	for (int j = head[i]; j; j = nxt[j]) {
		if (j == (in ^ 1))
			continue;
		const int u = to[j];
		const int finv = pow(f[u][minlen[u]], MOD - 2);
		memcpy(tmp[i][flg ^ 1] + summin, tmp[i][flg] + summin, (summax - summin + 1) * sizeof(int));
//		if (i == 4) {
//			std::cerr << "d" << i << ' ' << u << '\n';
//		}
		for (int a = summin - minlen[u]; a <= summax - maxlen[u]; ++a) {
			g[a] = (long long)tmp[i][flg ^ 1][a + minlen[u]] * finv % MOD;
//			if (i == 4)
//				std::cerr << g[a] << ' ';
			for (int b = minlen[u]; b <= maxlen[u]; ++b) {
				const long long z = (long long)g[a] * f[u][b];
				mod_add(-z, tmp[i][flg ^ 1][a + b]);
				const long long p = z % MOD * b % MOD * inv[a + b];
				mod_add(p, f[i][b + 1]);
				mod_add(p % MOD * (siz[i] - siz[u]), ans);
			}
		}
//		if (i == 4)
//			std::cerr << '\n';
	}
	++siz[i];
}

int ooo(const int x)
{
	return x < 0? x + MOD: x;
}

int main()
{
	std::iostream::sync_with_stdio(0);
	std::cin.tie(0);
	std::cout.tie(0);
	std::cerr.tie(0);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	inv[1] = 1;
	for (int i = 2; i <= 5000; ++i)
		inv[i] = -1ll * (MOD / i) * inv[MOD % i] % MOD;
	int c;
	std::cin >> c;
	int T;
	std::cin >> T;
	while (T--) {
		std::cin >> n;
		for (int i = 1; i <= n - 1; ++i) {
			int u;
			std::cin >> u;
			int v;
			std::cin >> v;
			add(i * 2, u, v);
			add(i * 2 + 1, v, u);
		}
		ans = 0;
//		std::cerr << T << "a\n";
		dfs(1, 0);
//		if (T == 4) {
////		std::cerr << "c\n";
//			for (int i = 1; i <= n; ++i) {
//				std::cerr << i << ' ' << minlen[i] << ' ' << maxlen[i] << ' ';
//				for (int j = minlen[i]; j <= maxlen[i]; ++j)
//					std::cerr << ooo(f[i][j]) << ' ';
//				std::cerr << '\n';
//			}
//		}
		std::cout << ooo(ans) << '\n';
		memset(head + 1, 0, n * sizeof(int));
	}
	return 0;
}

