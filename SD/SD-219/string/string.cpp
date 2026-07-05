#include <bits/stdc++.h>
#define ll long long

using namespace std;

constexpr int N = 1e5 + 5;

int C, T, n, k;
int a[N], b[N];
char s[N];

struct Sub1 {
	bool check() {
		return (n <= 15 && k <= 200);
	}
	
	bool chk(int s, int len) {
		for (int i = 1; i <= len; ++i) {
			b[i] = (s >> (i - 1) & 1);
		}
		int cnt = -1e9;
		for (int l = 1; l <= len; ++l) {
			for (int r = l; r <= len; ++r) {
				int flag = 1;
				for (int i = 1; i <= min(r - l + 1, n); ++i) {
					if (b[l + i - 1] < a[i]) {
						flag = 2;
						break;
					} else if (b[l + i - 1] > a[i]) {
						flag = 0;
						break;
					}
				}
				if (flag == 2 || (flag == 1 && r - l + 1 < n)) {
					++cnt;
				} else if (cnt < 0 && (flag == 1 && r - l + 1 == n)) {
					cnt += 1e9;
				}
			}
		}
		return cnt == k;
	}
	
	void write(int len) {
		for (int i = 1; i <= len; ++i) {
			cout << b[i];
		}
		cout << '\n';
	}
	
	void solve() {
		for (int len = 1; len <= 15; ++len) {
			for (int s = 0; s < (1 << len); ++s) {
				if (chk(s, len)) {
					write(len);
					return;
				}
			}
		}
		cout << "Impossible\n";
	}
} S1;

struct Sub2 {
	int p[N], p2[N], ans[N], len;
	
	bool check() {
		bool flag = true;
		for (int i = 1; i <= n; ++i) {
			flag &= (a[i] == 0);
		}
		return flag;
	}
	
	void solve() {
		len = 0;
		memset(ans, 0, sizeof(ans));
		if (n == 1 || n * (n + 1) / 2 - 1 > k) {
			cout << "Impossible\n";
			return;
		}
		int m = 0, cnt = 1;
		while (m < n || k > (n - 1) * (n - 1)) {
			assert(cnt <= k);
			k -= cnt;
			p[++m] = 0;
			if (cnt < n - 1) {
				++cnt;
			}
		}
//		cerr << "m: " << m << '\n';
		for (int i = 0; i <= k; ++i) {
			int w = k, m2 = m, cnt1 = cnt;
//			if (i == 4) cerr << "???: " << n << ' ' << m << ' ' << w << ' ' << cnt << '\n';
			for (int j = 1; j <= m; ++j) {
				p2[j] = p[j];
			}
			for (int j = 1; j <= i; ++j) {
				w -= cnt1;
				p2[++m2] = 0;
				if (cnt1 < n - 1) {
					++cnt1;
				}
			}
			if (w < 0) {
				break;
			} else if (w > 0) {
				p2[++m2] = cnt1 = 1;
			}
			while (w) {
				while (cnt1 <= w) {
					w -= cnt1;
					p2[++m2] = 0;
					if (cnt1 < n - 1) {
						++cnt1;
					}
				}
				if (w && w < cnt1) {
					p2[++m2] = 1;
					cnt1 = 1;
				}
			}
			assert(w == 0);
			if (!len || m2 < len) {
				len = m2;
				for (int j = 1; j <= len; ++j) {
					ans[j] = p2[j];
				}
			}
		}
		for (int i = 1; i <= len; ++i) {
			cout << ans[i];
		}
		cout << '\n';
	}
} S2;

void Solve() {
	cin >> n >> k >> s + 1;
	for (int i = 1; i <= n; ++i) {
		a[i] = (s[i] == '1');
	}
	
	if (S1.check()) {
		S1.solve();
	} else if (S2.check()) {
		S2.solve();
	}
}

signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	cin >> C >> T;
	while (T--) {
		Solve();
	}
	
	return 0;
}
