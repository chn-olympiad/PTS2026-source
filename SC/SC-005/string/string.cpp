#include <bits/stdc++.h>
using namespace std;
#define rep(i, x, y) for (int i = (x); i <= y; i++)
#define per(i, x, y) for (int i = (x); i >= y; i--)
int read() {
	char c = getchar(); int s = 0, f = 1;
	while (!isdigit(c)) { if (c == '-') f = -1; c = getchar(); }
	while (isdigit(c)) s = s * 10 + (c ^ 48), c = getchar();
	return s * f;
}
int H, n, k, dp[3005][55]; pair<int, int> pr[3005][55]; string s;
void UPmn(int x, int y, int i, int j, int o) {
	if (dp[i][j] + o < dp[x][y]) dp[x][y] = dp[i][j] + o, pr[x][y] = {i, j};
} 
string t, Ans;
void dfs(int nw) {
	if (t.size() >= s.size()) {
		bool bl = 0; int cnt = 0;
		rep (i, 0, (int)t.size() - (int)s.size()) {
			if (t.substr(i, s.size()) == s) { bl = 1; break; }
		}
		if (bl) {
			rep (i, 0, (int)t.size() - 1) {
				rep (j, 1, (int)t.size() - i) {
					if (t.substr(i, j) < s) cnt++;
				}
			}
			if (cnt == k && t.size() < Ans.size()) Ans = t; 
		}
	}
	if (nw == 15) return ;
	string T = t;
	t = t + '0'; dfs(nw + 1); t = T;
	t = t + '1'; dfs(nw + 1); t = T;
}
void sol() {
	cin >> n >> k >> s; 
	if (H >= 1 && H <= 3) {
		Ans = "***********************************";
		dfs(0);
		if (Ans == "***********************************") cout << "Impossible\n";
		else cout << Ans << '\n';
		return ;
	}
	if (H >= 4 && H <= 6) { // 
		int o = n * (n + 1) / 2 - 1;
		if (n == 1 || o > k) return cout << "Impossible\n", void();
		rep (i, 0, 3004) rep (j, 0, 54) dp[i][j] = 1e9, pr[i][j] = {0, 0};
		dp[o][n - 1] = n;
		rep (i, o, k) {
			rep (j, 0, n - 1) {
				int x = min(j + 1, n - 1);
				if (i + x <= k) UPmn(i + x, x, i, j, 1);
				UPmn(i + 1, 1, i, j, 2);
			}
		}
		int mn = 1e9, x, y;
		rep (i, 0, n - 1) if (dp[k][i] < mn) mn = dp[k][i], x = k, y = i;
		vector<int> ans;
		while (x != o) {
			int nx = pr[x][y].first, ny = pr[x][y].second;
			ans.push_back(0);
			if (dp[nx][ny] - dp[x][y] == -2) ans.push_back(1);
			x = nx, y = ny;
		}
		rep (i, 1, n) cout << '0';
		per (i, (int)ans.size() - 1, 0) cout << ans[i];
		return cout << '\n', void();
	}
	
	
}
signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
	int T; cin >> H >> T;
	while (T--) sol();
	return 0;
}