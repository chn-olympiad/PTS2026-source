// Vanity Overriding Wisdom.

#include <bits/stdc++.h>
using std::cin; using std::cout;
using std::cerr; using std::endl;
using std::min; using std::max;
using std::vector; using std::sort;

using ll = long long;
using u32 = uint32_t;
using u64 = uint64_t;

constexpr uint INF = -1u;

namespace FastIO {
	int fastio_digit[67], fastio_len = 0;
	template <typename T> inline T read() { T x = 0; int w = 0, ch = getchar(); while (!isdigit(ch)) w |= (ch == '-'), ch = getchar(); while (isdigit(ch)) x = (x * 10) + (ch ^ '0'), ch = getchar(); return w ? -x : x; }
	template <typename T> inline void write(T x) { do fastio_digit[++fastio_len] = (x % 10), x /= 10; while (x != 0); while (fastio_len > 0) putchar(fastio_digit[fastio_len--] ^ '0'); }
	template <typename T> inline void print(T x) { if (x < 0) putchar('-'), x = -x; write<T>(x); }
	template <typename T> inline void print(T x, char end) { print<T>(x), putchar(end); }
}; using namespace FastIO;

struct Info {
	int i, j, r, o;
	Info () {}
	Info (int I, int J, int R, int O) : 
		i(I), j(J), r(R), o(O) {}
};

#define MAXN 203
#define MAXK 3005
char s[MAXN];
int fail[MAXN], cborder[MAXN], nxt[MAXN][2], inc[MAXN][2];
std::vector<uint> dp[MAXN][MAXK][2];
void solve() {
	int n = read<int>(), k = read<int>(); scanf("%s", s + 1);
	const int maxj = (n <= 50 && k <= 2000 ? k + 1 : max(4 * k / n, 240) + 5);
	for (int i = 0; i <= n; ++i) 
		for (int r = 0; r <= k; ++r) 
			for (int o : {0, 1}) dp[i][r][o] = std::vector<uint>(maxj, INF);
	auto decrypt = [&](uint I, uint J, uint R, uint O) -> uint {
		return ((I * (k + 1) + J) * (k + 1) + R) * 2 + O;
	};
	auto encrypt = [&](int &I, int &J, int &R, int &O, uint stat) -> void {
		O = stat % 2, stat /= 2;
		J = stat / (k + 1), R = stat - J * (k + 1);
		I = J / (k + 1), J = J - I * (k + 1);
	};
	fail[1] = 0;
	for (int i = 2, j = 0; i <= n; ++i) {
		while (j > 0 && s[j + 1] != s[i]) j = fail[j];
		fail[i] = (j += (s[j + 1] == s[i]));
	}
	cborder[0] = 0;
	for (int i = 1; i <= n; ++i) 
		cborder[i] = cborder[fail[i]] + (i != n);
	for (int i = 0; i <= n; ++i) for (int j : {0, 1}) {
		int pos = i;
		while (pos > 0 && (pos == n || s[pos + 1] != j + '0')) pos = fail[pos];
		nxt[i][j] = (pos + (s[pos + 1] == j + '0'));
	}
	for (int i = 0; i <= n; ++i) {
		inc[i][0] = (s[1] == '1'), inc[i][1] = 0;
		int pos = i;
		while (pos > 0) inc[i][0] += (pos != n && s[pos + 1] == '1'), pos = fail[pos];
	}
	dp[0][0][0][0] = 0;
	std::queue<Info> q; q.push(Info(0, 0, 0, 0));
	// cerr << endl << endl;
	while (!q.empty()) {
		Info cur = q.front(); q.pop();
		int i = cur.i, j = cur.j, r = cur.r, o = cur.o;
		// cerr << "visiting " << i << ' ' << j << ' ' << r << ' ' << o << endl;
		if (r == k && o == 1) {
			std::string ans = "";
			while (max({i, j, r, o}) > 0) {
				int ii, jj, rr, oo; encrypt(ii, jj, rr, oo, dp[i][r][o][j]);
				bool flag = false;
				for (int step : {0, 1}) {
					int iii = nxt[ii][step], jjj = jj + inc[ii][step], rrr = rr + jjj + cborder[iii], ooo = oo | (iii == n);
					if (iii == i && jjj == j && rrr == r && ooo == o) {
						flag = true, ans.push_back((char)(step + '0'));
						i = ii, j = jj, r = rr, o = oo;
						break;
					}
				}
				if (!flag) return (void)puts("Unexpected Verdict");
			}
			std::reverse(ans.begin(), ans.end());
			printf("%s\n", ans.c_str());
			return;
		}
		for (int step : {0, 1}) {
			int ii = nxt[i][step], jj = j + inc[i][step], rr = r + jj + cborder[ii], oo = o | (ii == n);
			// cerr << "  step: " << step << endl;
			// cerr << "    nxt = (" << ii << ", " << jj << ", " << rr << ", " << oo << ")" << endl;
			if (jj < maxj && rr <= k && dp[ii][rr][oo][jj] == INF) 
				dp[ii][rr][oo][jj] = decrypt(i, j, r, o), q.push(Info(ii, jj, rr, oo));
		}
	}
	puts("Impossible");
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c = read<int>(), t = read<int>();
	while (t--) solve();
	return (c ^ c);
}
