#include<bits/stdc++.h>
using namespace std;

namespace MyNamespace {
typedef long long ll;
typedef signed char schar;
typedef unsigned char uchar;

inline namespace MyIO {
	inline ll rd() {
		char ch = getchar();
		ll s = 0, w = 1;
		while (!isdigit(ch)) {
			if (ch == '-') w = -1;
			ch = getchar();
		}
		while (isdigit(ch)) {
			s = (s << 3) + (s << 1) + (ch ^ 48);
			ch = getchar();
		}
		return (s * w);
	}
	template<typename T>
	inline void wr(T x) {
		if (x < 0) x = -x, putchar('-');
		if (x > 9) wr(x / 10);
		putchar(x % 10 + 48);
		return;
	}
	inline void wrsp() {}
	template<typename T, typename... Args>
	inline void wrsp(T x, Args... args) { wr(x), putchar(' '), wrsp(args...); }
	inline void wrln() { putchar('\n'); }
	template<typename T>
	inline void wrln(T x) { wr(x), wrln(); }
	template<typename T, typename... Args>
	inline void wrln(T x, Args... args) { wrsp(x), wrln(args...); }
}

inline namespace Base {
	#define bug(x) << #x << '=' << (x) << ' '
	#define siz(A) int((A).size())

	template<typename T>
	constexpr inline T& Max(T &x, const T &y) { return x = max(x, y); }
	template<typename T>
	constexpr inline T& Min(T &x, const T &y) { return x = min(x, y); }
}

constexpr int fn = 200, fm = 3000, gk = 3010;
constexpr int N = fn + 10, M = fm + 10, K = gk + 10;

int tp;

int n, m; schar a[N];

namespace {
	int pmt[N], lt[N];
	int nxt[N][2], D[N][2], C[N][2];
	void proc_automaton() {
		a[n + 1] = 2;
		pmt[0] = pmt[1] = 0;
		for (int i = 2, j = 0; i <= n; ++i) {
			while (j > 0 && a[i] != a[j + 1]) j = pmt[j];
			if (a[i] == a[j + 1]) ++j;
			pmt[i] = j;
		}

		lt[0] = 0;
		for (int i = 1; i <= n; ++i) {
			int j = i;
			lt[i] = 0;
			while (j > 0) {
				lt[i] += j;
				j = pmt[j];
			}
			if (i == n) --lt[i];
		}

		// for (int ch = 0; ch <= 1; ++ch) {
		// 	if (ch == a[1]) nxt[0][ch] = 1;
		// 	else nxt[0][ch] = 0;
		// 	D[0][ch] = C[0][ch] = 0;
		// 	int j = i;
		// 	while (1) {
		// 		if (j < n) {
		// 			if (a[j + 1] < ch) C[i][ch] += j;
		// 			else if (a[j + 1] > ch) C[i][ch] += j, ++D[i][ch];
		// 		}
		// 		else C[i][ch] += n - 1;
		// 		if (j == 0) break;
		// 		j = pmt[j];
		// 	}
		// }
		for (int i = 0; i <= n; ++i) {
			for (int ch = 0; ch <= 1; ++ch) {
				// copy(a + 1, a + i + 1, b + 1);
				// b[i + 1] = ch;

				// nxt[i][ch] = n + 1;
				// for (int j = 1; j <= i; ++j) {
				// 	if (equal(b + )) {
				// 		nxt[i][ch] = j;
				// 		break;
				// 	}
				// }

				if (ch == a[i + 1]) nxt[i][ch] = i + 1;
				else {
					if (i == 0) nxt[i][ch] = 0;
					else nxt[i][ch] = nxt[pmt[i]][ch];
				}

				D[i][ch] = C[i][ch] = 0;
				int j = i;
				while (1) {
					if (j < n) {
						if (a[j + 1] < ch) C[i][ch] += j;
						else if (a[j + 1] > ch) C[i][ch] += j, ++D[i][ch];
					}
					else C[i][ch] += n - 1;
					if (j == 0) break;
					j = pmt[j];
				}
				// cerr bug(i) bug(ch) bug(nxt[i][ch]) bug(C[i][ch]) bug(D[i][ch]) << endl;
			}
		}
		return;
	}
}

namespace {
	// constexpr int fn = 50, gk = 200, fm = 500;
	// constexpr int N = fn + 5, K = gk + 10, M = fm + 10;
	// constexpr int fm = 5;
	// constexpr int M = fm + 1;

	int len;
	bitset<M> dp[K][N][2];
	// int fr[K][N][M][2];

	uchar ans[K];
	bool could;
	template<bool flag>
	bool solve(int _len) {
		len = _len;
		for (int i = 0; i <= len; ++i) for (int j = 0; j <= n; ++j) {
			// for (int k = 0; k <= m; ++k) dp[i][j][0][k] = dp[i][j][1][k] = 0;
			dp[i][j][0].reset(), dp[i][j][1].reset();
		}

		dp[0][0][0][0] = 1;
		for (int i = 0; i < len; ++i) for (int j = 0; j <= n; ++j) for (int u = 0; u <= 1; ++u) if (dp[i][j][u].any()) {
			// cerr bug(i) bug(j) bug(u) bug(dp[i][j][u]) << endl;
			for (int ch = 0; ch <= 1; ++ch) {
				int diff = C[j][ch] + D[j][ch] * (len - i);
				if (diff <= m) dp[i + 1][nxt[j][ch]][u || nxt[j][ch] == n] |= dp[i][j][u] << diff;
			}
		}

		for (int j = 0; j <= n; ++j) if (m - lt[j] >= 0 && dp[len][j][1][m - lt[j]]) {
			if (flag) {
				int u = 1, k = m - lt[j];
				for (int i = len; i >= 1; --i) {
					for (int p = 0; p <= n; ++p) for (int v = 0; v <= 1; ++v) {
						for (int ch = 0; ch <= 1; ++ch) {
							int diff = C[p][ch] + D[p][ch] * (len - (i - 1));
							if (k - diff >= 0 && nxt[p][ch] == j && (v || nxt[p][ch] == n) == u && dp[i - 1][p][v][k - diff]) {
								j = p, u = v, k -= diff;
								ans[i] = ch;
								goto Found;
							}
							// if (diff <= m) dp[i + 1][nxt[j][ch]][u || nxt[j][ch] == n] |= dp[i][j][u] << diff;
						}
					}
					// #warning assert
					// cerr bug(i) bug(j) bug(u) bug(k) << endl;
					// assert(0);
					Found:;
				}
				for (int i = 1; i <= len; ++i) putchar(ans[i] + '0');
			}
			// cerr bug(j) bug(lt[j]) << endl;
			return 1;
		}

		bool fl = 0;
		for (int j = 0; j <= n; ++j) if (m - lt[j] >= 0) {
			for (int k = 0; k <= m - lt[j]; ++k) if (dp[len][j][1][k]) { fl = 1; break; }
			if (fl) break;
		}
		if (!fl) {
			could = 0;
		}
		return 0;
	}
	void proc_dp() {
		// len = 402;
		// cerr bug(solve()) << endl;
		if (count(a + 1, a + n + 1, 1) == 0) {
			int lef = n - 1, rig = gk + 5; // (lef, rig]
			while (lef + 1 < rig) {
				int mid = (lef + rig) >> 1;
				(solve<0>(mid) ? rig : lef) = mid;
			}
			len = rig;
			solve<1>(len);
		}
		else {
			could = 1;
			for (len = n; len <= gk; ++len) {
				if (solve<1>(len)) break;
				if (!could) { len = gk + 1; break; }
			}
		}

		if (len > gk) {
			printf("Impossible");
		}
		else {
			// wrln(len);
		}
		wrln();
		return;
	}
}

void solve_tc() {
	n = rd(), m = rd();
	// cerr bug(n) bug(m) << endl;
	ignore = scanf("%s", a + 1);
	for (int i = 1; i <= n; ++i) a[i] -= '0';

	if (count(a + 1, a + n + 1, 1) == 0 && n == 2) {
		for (int i = 1; i <= m; ++i) wr(0);
		wrln();
		return;
	}
	if (count(a + 1, a + n + 1, 0) == 0 && n == 2) {
		for (int i = 1; i <= m; ++i) wr(1);
		wrln();
		return;
	}

	proc_automaton();

	proc_dp();
	return;
}
void NamespaceMain() {
	tp = rd(); int T = rd();
	while (T--) solve_tc();
	return;
}
}
int main() {
	ignore = freopen("string.in", "r", stdin);
	ignore = freopen("string.out", "w", stdout);
	MyNamespace::NamespaceMain();
	return 0;
}