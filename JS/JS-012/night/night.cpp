// Vanity Overriding Wisdom.

#include <bits/stdc++.h>
using std::cin; using std::cout;
using std::cerr; using std::endl;
using std::min; using std::max;
using std::vector; using std::sort;

using ll = long long;
using u32 = uint32_t;
using u64 = uint64_t;

constexpr int LG = 4, pw4[] = {1, 4, 16, 64, 256, 1024};

namespace FastIO {
	int fastio_digit[67], fastio_len = 0;
	template <typename T> inline T read() { T x = 0; int w = 0, ch = getchar(); while (!isdigit(ch)) w |= (ch == '-'), ch = getchar(); while (isdigit(ch)) x = (x * 10) + (ch ^ '0'), ch = getchar(); return w ? -x : x; }
	template <typename T> inline void write(T x) { do fastio_digit[++fastio_len] = (x % 10), x /= 10; while (x != 0); while (fastio_len > 0) putchar(fastio_digit[fastio_len--] ^ '0'); }
	template <typename T> inline void print(T x) { if (x < 0) putchar('-'), x = -x; write<T>(x); }
	template <typename T> inline void print(T x, char end) { print<T>(x), putchar(end); }
}; using namespace FastIO;

#define MAXN 253
#define MAXS ((MAXN) * 2 + 1)
#define MAXL ((LG) + 1)

int a[MAXN], sa[MAXN], b[MAXN];
int dp[MAXN][MAXL][MAXN], sidok[5][MAXN][MAXN];
int dp2[MAXN][MAXN];
int otime[MAXN];

void init(int l, int r, int n) {
	sidok[l][l][r] = 1;
	std::queue<std::pair<int, int>> q;
	q.push({l, r});
	while (!q.empty()) {
		int x = q.front().first, y = q.front().second; q.pop();
		if (x + y == n) continue;
		if (x > 0 && !sidok[l][x - 1][y + 2]) 
			sidok[l][x - 1][y + 2] = 2, q.push({x - 1, y + 2});
		if (y > 0 && !sidok[l][x + 2][y - 1]) 
			sidok[l][x + 2][y - 1] = 1, q.push({x + 2, y - 1});
	}
}

bool checkr2(int n, int m, int k, int op) {
	if (k * m > n) return false;
	for (int i = 1; i <= n; ++i) sa[i] = (sa[i - 1] ^ a[i]);
	for (int sep = 1; sep <= m + 1; ++sep) for (int mst = 0; mst <= n; ++mst) {
		if (sep == 1 && mst != 0) continue;
		for (int i = 0; i <= m; ++i) for (int j = 0; j <= n; ++j) dp2[i][j] = 0;
		
		dp2[sep - 1][mst] = 1;
		for (int i = sep; i <= m; ++i) {
			std::unordered_set<int> mp[3];
			for (int j = k, md = 0; j <= n; ++j, md = (md == 2 ? 0 : md + 1)) {
				if (dp2[i - 1][j - k]) mp[md].insert(sa[j - k]);
				if (mp[md].count(sa[j] ^ b[i])) dp2[i][j] = 1;
			}
		}
		for (int j = 0; j <= n; ++j) dp2[0][j] = dp2[m][j];
		for (int i = 1; i + 1 < sep; ++i) {
			std::unordered_set<int> mp[3];
			for (int j = k * 2, md = 0; j <= n; ++j, md = (md == 2 ? 0 : md + 1)) {
				if (dp2[i - 1][j - k * 2]) mp[md].insert(sa[j - k * 2]);
				if (mp[md].count(sa[j] ^ b[i])) dp2[i][j] = 1;
			}
		}
		
		auto printAns = [&](int j) -> void {
			puts("Yes");
			std::vector<int> vec;
			int lstj = j, cur = sep - 2;
			while (cur > 0) {
				for (int _ = lstj - k * 2; _ >= 0; _ -= 3) if (dp2[cur - 1][_]) 
					{ otime[cur] = lstj - _, lstj = _; break; }
				--cur;
			}
			cur = m;
			while (cur >= sep) {
				for (int _ = lstj - k; _ >= 0; _ -= 3) if (dp2[cur - 1][_]) 
					{ otime[cur] = lstj - _, lstj = _; break; }
				--cur;
			}
			
			int copy_time = __builtin_ctz(k);
			for (int i = 1; i <= copy_time; ++i) {
				for (int pos = 1; pos <= m; ++pos) {
					for (int x = 0; x < (1 << (i - 1)); ++x) vec.push_back(1);
					if (i == copy_time && pos >= sep) {
						int addi = (otime[pos] - k) / 3;
						for (int x = 0; x < addi; ++x) vec.push_back(1), vec.push_back(2), vec.push_back(2);
					}
				}
			}
			for (int pos = 1; pos <= sep - 2; ++pos) {
				for (int x = 0; x < k; ++x) vec.push_back(2);
				int addi = (otime[pos] - 2 * k) / 3;
				for (int x = 0; x < addi; ++x) vec.push_back(1), vec.push_back(2), vec.push_back(2);
			}
			
			if (sep != 1) {
				int x = mst, y = n - j;
				std::vector<int> oper;
				while (x != k || y != 0) if (sidok[k][x][y] == 1) {
					oper.push_back(1), x -= 2, y += 1;
				} else {
					oper.push_back(2), x += 1, y -= 2;
				}
				std::reverse(oper.begin(), oper.end());
				for (auto &&u : oper) vec.push_back(u);
			}
			for (auto &&u : vec) u ^= op;
			std::reverse(vec.begin(), vec.end());
			for (auto &&u : vec) print<int>(u, ' ');
			puts("");
		};
		
		if (sep == 1) {
			if (dp2[m][n]) { printAns(n); return true; }
		} else {
			for (int j = mst; j <= n; ++j) if (dp2[sep - 2][j] && sidok[k][mst][n - j] != 0) 
				{ printAns(j); return true; }
		}
	}
	return false;
}

bool checkr(int n, int m, int k, int op) {
	// If k != 1: each number equals any (k + 3 * (arbitrary_number)) numbers in a row with XOR equal to itself
	// Hence, if k != 1, DP is almost useless here... We need a separate checking function.
	if (k != 1) return checkr2(n, m, k, op);
	// For k = 1:
	// From sep to m: 1 1 4 4 16 16 16 64 64 64 ...
	// Each changing number can be decreased by 3 as long as the sequence remains non-decreasing.
	// From 1 to (sep-2): 2 2 2 2 2 2 2 2 ...
	// Each number can be 2/5/8/11/......
	// For (sep-1) only need to check the remaining lengths.
	for (int i = 1; i <= n; ++i) sa[i] = (sa[i - 1] ^ a[i]);
	for (int sep = 1; sep <= m + 1; ++sep) for (int mst = 0; mst <= n; ++mst) {
		if (sep == 1 && mst != 0) continue;
		for (int i = 0; i <= m; ++i) for (int s = 0; s <= LG; ++s) 
			for (int j = 0; j <= n; ++j) dp[i][s][j] = 0;
		dp[sep - 1][0][mst] = 1;
		for (int i = sep; i <= m; ++i) for (int s = 0; s <= LG; ++s) {
			for (int j = 0, limj = n - (n - i + 1) * pw4[s]; j <= limj; ++j) if (dp[i - 1][s][j]) {
				for (int t = s; t <= LG; ++t) if (j + pw4[t] <= n && (sa[j + pw4[t]] ^ sa[j]) == b[i]) 
					dp[i][t][j + pw4[t]] = 1;
			}
		}
		for (int s = 0; s <= LG; ++s) for (int j = 0; j <= n; ++j) dp[0][s][j] = dp[m][s][j];
		for (int i = 1; i + 1 < sep; ++i) for (int s = 0; s <= LG; ++s) {
			for (int j = 0, limj = n - (sep - i - 1) * pw4[s] * 2; j <= limj; ++j) if (dp[i - 1][s][j]) {
				for (int t = s; t <= LG; ++t) if (j + pw4[t] * 2 <= n && (sa[j + pw4[t] * 2] ^ sa[j]) == b[i]) 
					dp[i][t][j + pw4[t] * 2] = 1;
			}
		}
		auto printAns = [&](int s, int j) -> void {
			puts("Yes");
			// printf("debug: op = %d, s = %d, j = %d\n", op, s, j);
			// printf("sep = %d, mst = %d\n", sep, mst);
			std::vector<int> vec;
			int lsts = s, lstj = j, cur = sep - 2;
			while (cur > 0) {
				lstj -= pw4[lsts] * 2, otime[cur] = lsts;
				for (int _ = 0; _ <= lsts; ++_) 
					if (dp[cur - 1][_][lstj]) { lsts = _; break; }
				--cur;
			}
			cur = m;
			while (cur >= sep) {
				lstj -= pw4[lsts], otime[cur] = lsts;
				for (int _ = 0; _ <= lsts; ++_) 
					if (dp[cur - 1][_][lstj]) { lsts = _; break; }
				--cur;
			}
			// for (int i = 1; i <= m; ++i) print<int>(otime[i], " \n"[i == m]);
			for (int w = 1; w <= LG; ++w) {
				int cnt = 0;
				for (int i = sep; i <= m; ++i) cnt += (otime[i] >= w);
				cnt *= pw4[w - 1];
				for (int _ = 1; _ <= cnt; ++_) vec.push_back(1);
				for (int _ = 1; _ <= cnt * 2; ++_) vec.push_back(2);
			}
			for (int i = 1; i <= sep - 2; ++i) {
				vec.push_back(2);
				for (int w = 1; w <= LG; ++w) if (otime[i] >= w) {
					for (int _ = 1; _ <= pw4[w - 1] * 2; ++_) vec.push_back(1);
					for (int _ = 1; _ <= pw4[w]; ++_) vec.push_back(2);
				} else break;
			}
			if (sep != 1) {
				int x = mst, y = n - j;
				std::vector<int> oper;
				while (x != k || y != 0) if (sidok[k][x][y] == 1) {
					oper.push_back(1), x -= 2, y += 1;
				} else {
					oper.push_back(2), x += 1, y -= 2;
				}
				std::reverse(oper.begin(), oper.end());
				for (auto &&u : oper) vec.push_back(u);
			}
			for (auto &&u : vec) u ^= op;
			std::reverse(vec.begin(), vec.end());
			for (auto &&u : vec) print<int>(u, ' ');
			puts("");
		};
		if (sep == 1) {
			for (int s = 0; s <= LG; ++s) if (dp[m][s][n] == 1) {
				printAns(s, n); return true;
			}
		} else {
			for (int s = 0; s <= LG; ++s) for (int j = mst; j <= n; ++j) 
				if (dp[sep - 2][s][j] && sidok[k][mst][n - j] != 0) {
					printAns(s, j); return true;
			}
		}
	}
	return false;
}
void solve() {
	int n = read<int>(), m = read<int>();
	// printf("n = %d, m = %d\n", n, m);
	for (int i = 1; i <= n; ++i) a[i] = read<int>();
	for (int i = 1; i <= m; ++i) b[i] = read<int>();
	int xall = 0;
	for (int i = 1; i <= n; ++i) xall ^= a[i];
	for (int i = 1; i <= m; ++i) xall ^= b[i];
	if (xall != 0) return (void)puts("No");
	for (int k : {1, 2, 4}) {
		for (int op : {0, 3}) {
			if (checkr(n, m, k, op)) return;
			std::reverse(a + 1, a + n + 1);
			std::reverse(b + 1, b + m + 1);
		}
	}
	puts("No");
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c = read<int>(), t = read<int>();
	for (int k : {1, 2, 4}) init(k, 0, 250);
	while (t--) solve();
	return (c ^ c);
}
