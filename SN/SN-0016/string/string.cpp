// SN-0016 chenquanlin xi'an gaoxindiyizhongxue
#include <bits/stdc++.h>
using namespace std;
const int N = 55, M = 2005;
int C, T;
int n, K;
string s;
namespace S1 {
	string ans;
	int tg;
	void chk(int lim, string &t) {
		int err = 0;
		for (int i = 1; i + n - 1 <= lim; i++) {
			int fg = 1;
			for (int j = 1; j <= n; j++)
				if (t[i + j - 1] != s[j]) {
					fg = 0;
					break;
				}
			if (fg) err = 1;
		}
		if (!err) return;
		int cnt = 0;
		for (int i = 1; i <= lim; i++) {
			int f = 0;
			for (int j = i, d = 0; j <= lim; j++) {
				++d;
				if (!f && t[j] > s[d]) break;
				if (t[j] < s[d]) f = 1;
				if (f || j - i + 1 < n) ++cnt;
			}
		}
		if (cnt == K) tg = 1, ans = t;
	}
	void dfs(int x, string &t, int lim) {
		if (x > lim) return chk(lim, t);
		t += "0";
		if (!tg) dfs(x + 1, t, lim);
		t.pop_back();
		t += "1";
		if (!tg) dfs(x + 1, t, lim);
		t.pop_back();
	}
	void main() {
		tg = 0;
		cin >> n >> K;
		cin >> s;
		s = " " + s;
		for (int ln = n; ln <= 15; ++ln) {
			string w = " ";
			dfs(1, w, ln);
			if (tg) {
				for (int i = 1; i <= ln; i++) cout << ans[i];
				cout << '\n';
				return;
			}
		}
		cout << "Impossible\n";
	}
}

bool dp[M][N][M][2];
namespace S2 {
	vector<int>v;
	void solve(int i, int j, int k, int w) {
		if (i == 0) return;
		if (j) {
			if (dp[i - 1][j - 1][k - j][w]) solve(i - 1, j - 1, k - j, w), v.push_back(0);
			else if (j == n - 1) {
				if (w) {
					if (dp[i - 1][j][k - j][0]) solve(i - 1, j, k - j, 0), v.push_back(0);
					else if (dp[i - 1][j][k - j][1]) solve(i - 1, j, k - j, 1), v.push_back(0);
				}
				else {
					if (dp[i - 1][j][k - j][0]) solve(i - 1, j, k - j, 0), v.push_back(0);
				}
			}
		}
		else {
			for (int t = 0; t <= n - 1; t++)
				if (dp[i - 1][t][k][w]) {
					solve(i - 1, t, k, w);
					v.push_back(1);
					return;
				}
		}
	}
	void main() {
		cin >> n >> K;
		cin >> s;
		if (n == 1 || n * (n - 1) / 2 > K) return cout << "Impossible\n", void();
		memset(dp, 0, sizeof dp);
		dp[0][0][0][0] = 1;
		v.clear();
		for (int i = 1; i < M; i++)
			for (int j = 0; j <= n - 1; j++) {
				for (int k = j; k <= K; k++) {
				if (j) {
					if (dp[i - 1][j - 1][k - j][0]) dp[i][j][k][0] = 1;
					if (dp[i - 1][j - 1][k - j][1]) dp[i][j][k][1] = 1;
					if (j == n - 1) {
						if (dp[i - 1][j][k - j][0]) dp[i][j][k][0] = dp[i][j][k][1] = 1;
						if (dp[i - 1][j][k - j][1]) dp[i][j][k][1] = 1;
					}
				}
				else {
					for (int t = 0; t <= n - 1; t++)
						for (int w = 0; w < 2; w++)
							if (dp[i - 1][t][k][w]) dp[i][0][k][w] = 1;
				}
			}
			if (dp[i][j][K][1]) {
				solve(i, j, K, 1);
				for (int i : v) cout << i;
				cout << '\n';
				return;
			} 
		}
		cout << "Impossible\n";
	}
}

namespace S3 {
	vector<int>v;
	void solve(int i, int j, int k, int w) {
		if (i == 0) return;
		if (j) {
			v.push_back(1);
			if (j < n) {
				if (k >= i && dp[i - 1][j - 1][k - i][w]) solve(i - 1, j - 1, k - i, w);
			}
			else {
				if (w) {
					if (k >= n - 1 && dp[i - 1][j - 1][k - (n - 1)][0]) solve(i - 1, j - 1, k - (n - 1), 0);
					else if (k >= n - 1 && dp[i - 1][j - 1][k - (n - 1)][1]) solve(i - 1, j - 1, k - (n - 1), 1);
					else if (k >= n - 1 && dp[i - 1][j][k - (n - 1)][0]) solve(i - 1, j, k - (n - 1), 0);
					else if (k >= n - 1 && dp[i - 1][j][k - (n - 1)][1]) solve(i - 1, j, k - (n - 1), 1);
				}
				else {
					if (k >= n - 1 && dp[i - 1][j - 1][k - (n - 1)][0]) solve(i - 1, j - 1, k - (n - 1), 0);
					else if (k >= n - 1 && dp[i - 1][j][k - (n - 1)][0]) solve(i - 1, j, k - (n - 1), 0);
				}
			}
		}
		else {
			v.push_back(0);
			for (int t = 0; t <= n; t++)
				if (k >= i && dp[i - 1][t][k - i][w]) {
					solve(i - 1, t, k - i, w);
					break;
				}
		}
		
	}
	void main() {
		cin >> n >> K;
		cin >> s;
		if (n * (n - 1) / 2 > K) return cout << "Impossible\n", void();
		memset(dp, 0, sizeof dp);
		dp[0][0][0][0] = 1;
		v.clear();
		for (int i = 1; i < K; i++)
			for (int j = 0; j <= n; j++) {
				for (int k = j; k <= K; k++) {
					if (j) {
						if (j < n) {
							if (k >= i && dp[i - 1][j - 1][k - i][0]) dp[i][j][k][0] = 1;
							if (k >= i && dp[i - 1][j - 1][k - i][1]) dp[i][j][k][1] = 1;
						}
						else {
							if (k >= n - 1 && dp[i - 1][j - 1][k - (n - 1)][0]) dp[i][j][k][0] = dp[i][j][k][1] = 1;
							if (k >= n - 1 && dp[i - 1][j - 1][k - (n - 1)][1]) dp[i][j][k][1] = 1;
							
							if (k >= n - 1 && dp[i - 1][j][k - (n - 1)][0]) dp[i][j][k][0] = dp[i][j][k][1] = 1;
							if (k >= n - 1 && dp[i - 1][j][k - (n - 1)][1]) dp[i][j][k][1] = 1;
						}
					}
					else {
						for (int t = 0; t <= n; t++)
							for (int w = 0; w < 2; w++)
								if (k >= i && dp[i - 1][t][k - i][w]) dp[i][0][k][w] = 1;
					}
				}
				if (dp[i][j][K][1]) {
					solve(i, j, K, 1);
					for (int i : v) cout << i;
					cout << '\n';
					return;
				}
			}
		cout << "Impossible\n";
	}
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> C >> T;
	while (T--) {
		if (C <= 3) S1::main();
		else if (4 <= C && C <= 6) S2::main();
		else S3::main();
	}
	return 0;
}
