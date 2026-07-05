#include <bits/stdc++.h>
using namespace std;
void solve1() {
	int n, k; string s; 
	cin >> n >> k >> s;
	for (int len = n; len <= 15; len++) {
		for (int S = 0; S < (1 << len); S++) {
			string str;
			for (int i = 0; i < len; i++) {
				if ((S >> i) & 1) str.push_back('1');
				else str.push_back('0'); 
			}
			int cnt = 0, flag = 0;
			for (int i = 0; i < len; i++) {
				string sub;
				for (int j = i; j < len; j++) {
					sub.push_back(str[j]);
					if (sub < s) cnt++;
					else if (sub == s) flag = 1;
				}
			}
			if (flag && cnt == k) return cout << str << endl, void();
		}
	}
	cout << "Impossible\n";
}
void solve2() {
	int n, k; string s;
	cin >> n >> k >> s;
	if (n == 1) return cout << "Impossible\n", void();
	vector<int> vl(2010); vl[1] = 1;
	for (int i = 2; i <= 2000; i++)
		vl[i] = vl[i - 1] + min(i, n - 1);
	vector<vector<int>> dp(2010, vector<int>(k + 10, 0x3f3f3f3f));
	vector<vector<int>> pre(2010, vector<int>(k + 10, -1));
	for (int i = n; i <= 2000; i++)
		if (vl[i] <= k)
			dp[0][k - vl[i]] = i, pre[0][k - vl[i]] = i;
	for (int i = 1; i <= 2000; i++) {
		for (int j = 0; j <= k; j++) {
			if (dp[i - 1][j] >= 0x3f3f3f3f) continue;
			dp[i][j] = dp[i - 1][j], pre[i][j] = 0;
		}
		for (int j = vl[i]; j <= k; j++) {
			if (dp[i - 1][j] >= 0x3f3f3f3f) continue;
			if (dp[i - 1][j] + i + 1 < dp[i][j - vl[i]]) {
				dp[i][j - vl[i]] = dp[i - 1][j] + i + 1;
				pre[i][j - vl[i]] = i;
			}
		}
	} 
	if (dp[2000][0] >= 0x3f3f3f3f) return cout << "Impossible\n", void();
	vector<int> vec;
	int x = 2000, y = 0;
	while (x >= 0) {
		if (pre[x][y] == 0) x--;
		else vec.push_back(pre[x][y]), y += vl[pre[x][y]], x--;
	}
	int len = 0;
	for (int i = 0; i < (int) vec.size(); i++) {
		for (int j = 1; j <= vec[i]; j++)
			cout << "0", len++;
		if (i != (int) vec.size() - 1)
			cout << "1", len++;
	}
	cout << '\n';
}
void solve3() {
	cout << "Impossible\n";
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	int c, T; cin >> c >> T;
	if (c <= 3) while (T--) solve1();
	else if (c >= 4 && c <= 6) while (T--) solve2();
	else if (c > 6) while (T--) solve3();
	return 0;
}
