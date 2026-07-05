#include <bits/stdc++.h>
//#define ONLINE_JUDGE
#define FILENAME "string" 

typedef long long ll;
constexpr int N = 3000 + 5;
int n, k, C;
std::string s, t, tmp;
int f[N], c_len[N], c_sub[N];

bool check(const std::string &a, const std::string &b) {
	int s = std::min(a.size(), b.size());
	for (int i = 0; i < s; ++i) {
		if (a[i] < b[i]) return true;
		if (a[i] > b[i]) return false;
	}
	return a.size() < b.size();
}

bool c_check(const std::string &t) {
	int sub = 0;
	for (int l = 0; l < t.size(); ++l) {
		tmp = "";
		for (int r = l; r < t.size(); ++r) {
			tmp += t[r];
			if (check(tmp, s)) {
				++sub;
			}
		}
	}
	return sub == k;
}

void solve() {
	std::cin >> n >> k;
	std::cin >> s;
	bool has_1 = 0;
	for (auto c : s) if (c == '1') has_1 = 1;
	if (4 <= C && C <= 6) {
		if ((n * (n + 1) >> 1) >= k) {
			std::cout << "Impossible\n";
			return;
		}
		memset(f, 0x3f, sizeof f);
		f[0] = 0;
		for (int i = 1; i <= k; ++i) {
			for (int j = 1;; ++j) {
				int x;
				if (j < n) x = j * (j + 1) >> 1;
				else {
					x = n * (n - 1) >> 1;
					x += (j - n + 1) * (n - 1);
				}
				if (x > i) break;
				int next = f[i - x] + j + 1;
				if (next < f[i]) {
					f[i] = next;
					c_len[i] = j;
					c_sub[i] = x;
				}
//				f[i] = std::min(f[i], f[i - x] + j + 1);
			}
		}
//		std::cerr << f[k] - 1 << "\n";
		for (int s = k; s;) {
//			std::cerr << "S = " << s << "\n";
			if (s != k) std::cout << "1";
			int j = c_len[s];
			s -= c_sub[s];
			while (j--) std::cout << "0";
		}
		std::cout << "\n";
	} else {
		bool flag = 0;
		for (int len = 1; len <= 15; ++len) {
			for (int i = 0; i < (1 << len); ++i) {
				t = "";
				for (int j = len - 1; j >= 0; --j) {
					t += char((i >> j) & 1) + '0';
				}
				if (c_check(t)) {
					flag = 1;
					break;
				}
			}
			if (flag) break;
		}
		if (!flag) std::cout << "Impossible\n";
		else std::cout << t << "\n";
	}
}

signed main() {
#ifndef ONLINE_JUDGE
	freopen(FILENAME ".in", "r", stdin);
	freopen(FILENAME ".out", "w", stdout);
#endif
	
	std::cin.tie(0);
	std::cout.tie(0);
	std::ios::sync_with_stdio(0);
	
	int _ = 1;
	 std::cin >> C >> _;
	while (_--) solve();
	
	return 0;
}

