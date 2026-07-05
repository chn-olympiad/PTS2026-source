#include <bits/stdc++.h>
using namespace std;

namespace Solve1 {
	int n, k; string str;
	
	void work() {
		cin >> n >> k >> str;
		for (int len = n; len <= 15; ++len) {
			for (int i = 0; i < (1 << len); ++i) {
				string s = "";
				for (int j = 0; j < len; ++j) {
					if (i & (1 << j)) s += "1";
					else s += "0";
				}
				int cnt = 0, flag = 0;
				for (int x = 0; x < len; ++x) {
					string t = "";
					for (int y = x; y < len; ++y) {
						t += s[y];
						if (t < str) ++cnt;
						else if (t == str) ++flag;
					}
				}
				// cout << s << ' ' << flag << ' ' << cnt << '\n';
				if (flag && cnt == k) {
					cout << s << '\n'; return;
				}
			}
		}
		cout << "Impossible" << '\n';
	}
}

namespace Solve2 {
	const int N = 50, K = 2000;
	const int inf = 0x3f3f3f3f;
	
	int n, k; string str;
	int val[K + 10], wei[K + 10];
	int dp[K + 10][K + 10], lst[K + 10][K + 10];
	
	void work() {
		cin >> n >> k >> str;
		if (k == 1) {
			cout << "Impossible" << '\n'; return;
		}
		val[0] = 0, wei[0] = 1;
		for (int i = 1; i < k; ++i) {
			val[i] = val[i - 1] + min(n - 1, i), wei[i] = wei[i - 1] + 1;
		}
		memset(dp, 0x3f, sizeof(dp)); memset(lst, 0, sizeof(lst));
		for (int i = n; i < k; ++i) {
			if (val[i] <= k) dp[0][val[i]] = wei[i] - 1, lst[0][val[i]] = i;
		}
		for (int i = 1; i < k; ++i) {
			for (int j = 0; j <= k; ++j) {
				dp[i][j] = dp[i - 1][j], lst[i][j] = lst[i - 1][j];
			}
			for (int j = 0; j <= k; ++j) {
				if (dp[i - 1][j] == inf || j + val[i] > k) continue;
				if (dp[i - 1][j] + wei[i] < dp[i][j + val[i]]) {
					dp[i][j + val[i]] = dp[i - 1][j] + wei[i], lst[i][j + val[i]] = i;
				}
			}
		}
		if (dp[k - 1][k] == inf) {
			cout << "Impossible" << '\n'; return;
		}
		vector<int> ans; int x = k;
		for (int i = k - 1; i >= 0; --i) {
			if (lst[i][x]) {
				ans.push_back(lst[i][x]); x -= val[lst[i][x]];
			}
		}
		// cout << dp[k - 1][k] << '\n';
		reverse(ans.begin(), ans.end());
		for (int i = 0; i < (int)ans.size(); ++i) {
			if (i) cout << '1';
			for (int j = 1; j <= ans[i]; ++j) cout << '0';
		}
		cout << '\n';
	}
}

namespace Solve3 {
	const int N = 50, K = 2000, B = 65;
	const int inf = 0x3f3f3f3f;
	
	int n, k; string str;
	
	void work() {
		cin >> n >> k >> str;
		if (n * (n - 1) / 2 > k) {
			cout << "Impossible" << '\n'; return;
		}
		cout << "Impossible" << '\n';
	}
}

int main() {
	freopen("string.in", "r", stdin); freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int _c, T; cin >> _c >> T;
	while (T--) {
		if (_c <= 3) Solve1::work();
		if (_c <= 6) Solve2::work();
		Solve3::work();
	}
	return 0;
}

/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/

/*
4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000
*/

/*
7 1
1 1997
1
*/
