#include <bits/stdc++.h>

#define rep(i, s, e) for(int i = s; i <= (e); ++i)
#define _rep(i, s, e) for(int i = s; i >= (e); --i)
#define fep(i, s, e) for(int i = s; i < (e); ++i)
#define _fep(i, s, e) for(int i = s; i > (e); --i)

// #define int long long
#define pii pair<int, int>

using namespace std;

constexpr int inf = numeric_limits<int>::max() >> 1;
constexpr int ninf = numeric_limits<int>::min() >> 1;
constexpr int mod = 998244353;
constexpr double eps = 1e-9;

int n, k;
string s;

namespace A {
	int cnt;
	bool flag;
	string cur;
	void solve() {
		rep(x, n, 15) {
			fep(st, 0, 1 << x) {
				cnt = flag = 0;
				fep(l, 0, x) {
					cur = "";
					fep(r, l, x) {
						cur += ((st >> r) & 1) ^ '0';
						if(cur < s) ++cnt;
						else if(cur == s) flag = 1;
						if(cnt > k) break;
					}
					if(cnt > k) break;
				}
				if(flag and cnt == k) {
					fep(i, 0, x) {
						putchar(((st >> i) & 1) ^ '0');
					}
					putchar('\n');
					return;
				}
			}
		}
		puts("Impossible");
		return;
	}
}

namespace B {
	int cur, cnt, dp[2005], prv[2005];
	void solve() {
		k -= n * (n + 1) / 2 - 1;
		if(n == 1 or k < 0) {
			puts("Impossible");
			return;
		}
		dp[0] = 0;
		rep(j, 1, k) {
			dp[j] = inf;
		}
		fep(i, 2, n) {
			cur = (i - 1) * i / 2;
			rep(j, cur, k) {
				if(dp[j - cur] + i < dp[j]) {
					prv[j] = i;
					dp[j] = dp[j - cur] + i;
				}
			}
		}
		cur = n - 1;
		rep(j, cur, k) {
			if(dp[j - cur] + 1 < dp[j]) {
				prv[j] = 1;
				dp[j] = dp[j - cur] + 1;
			}
		}
		cur = k, cnt = n;
		while(cur) {
			if(prv[cur] == 1) {
				++cnt;
				cur -= n - 1;
			} else {
				cur -= (prv[cur] - 1) * prv[cur] / 2;
			}
		}
		rep(i, 1, cnt) {
			putchar('0');
		}
		cur = k;
		while(cur) {
			if(prv[cur] == 1) {
				cur -= n - 1;
			} else {
				putchar('1');
				fep(i, 1, prv[cur]) {
					putchar('0');
				}
				cur -= (prv[cur] - 1) * prv[cur] / 2;
			}
		}
		putchar('\n');
		return;
	}
}

namespace C  {
	int x, l, r;
	bool tag[2005];
	char ans[2005];
	void solve() {
		if(k < n * (n + 1) / 2 - 1) {
			puts("Impossible");
			return;
		}
		x = n;
		while(true) {
			l = x * (x + 1) / 2 - (x - n + 1) * (x - n + 2) / 2;
			r = x * (x + 1) / 2 - 1;
			if(l <= k and k <= r) break;
			if(k < l) {
				puts("Impossible");
				return;
			}
			++x;
		}
		k = x * (x + 1) / 2 - k;
		rep(i, 1, x) {
			tag[i] = 0;
		}
		_rep(i, x - n + 1, 1) {
			if(k >= i) {
				tag[x - i + 1] = 1;
				k -= i;
			}
		}
		rep(i, 1, x) {
			ans[i] = '0';
			if(not tag[i]) continue;
			fep(j, 0, n) {
				if(ans[i - j] ^ '0') break;
				ans[i - j] = '1';
			}
		}
		rep(i, 1, x) {
			putchar(ans[i]);
		}
		putchar('\n');
		return;
	}
}

namespace D { void solve() {} }
namespace E { void solve() {} }
namespace F { void solve() {} }
namespace G { void solve() {} }

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int c, T; cin >> c >> T;
	while(T--) {
		cin >> n >> k >> s;
		if(c <= 3) A::solve();
		else if(c <= 6) B::solve();
		else if(c <= 9) C::solve();
		else if(c <= 12) D::solve();
		else if(c <= 15) E::solve();
		else if(c <= 18) F::solve();
		else G::solve();
	}
	return 0;
}

/*
log
10:48 开题
10:49 期望构造构造我跟你爆了
11:00 不管了，先拼一个 A 性质
11:23 欸我咋拼了这么久才拼完
11:29 会 B 了
11:36 额这个贪心会不会有点假啊
11:37 还真就是，写个 DP
11:50 B 过了，是不是马上 省选 Day1 > NOIP 了
11:58 会 C 了，这东西是不是和 B 差不多
12:03 彻底会 C 了，先想想 D
12:04 感觉并非容易，拼完 C 去开 T3 吧
12:05 上了个厕所
12:09 话说 C 的上界是多少
12:12 哦哦显然很小
12:22 欸这对吗
12:30 对吧，开写
12:44 C 写完了
*/