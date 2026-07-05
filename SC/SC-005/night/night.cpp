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
int H, n, m; bool bl = 0;
vector<int> vec, a, b, ans, res;
void dfs(int nw) {
	if (nw == n - m) {
		if (vec == b) ans = res, bl = 1;
		return ;
	}
	vector<int> orivec = vec;
	vec.insert(vec.begin(), vec.back() ^ vec[vec.size() - 2]);
	vec.pop_back(), vec.pop_back(); res.push_back(2);
	dfs(nw + 1); vec = orivec; res.pop_back();
	vec.push_back(vec[0] ^ vec[1]);
	vec.erase(vec.begin()), vec.erase(vec.begin()); res.push_back(1);
	dfs(nw + 1); vec = orivec; res.pop_back();
}
bool dp[255][255][2]; int A[255], B[255]; array<int, 3> pr[255][255][2];
void sol() {
	n = read(), m = read();
	a.clear(); b.clear(), ans.clear(), res.clear(); bl = 0;
	rep (i, 1, n) {
		int x = read();
		a.push_back(x);
	}
	vec = a;
	rep (i, 1, m) {
		int x = read();
		b.push_back(x);
	}
	if (H == 3) {
		int sum = 0;
		for (auto to : a) sum ^= to;
		if (sum == b.back()) {
			cout << "Yes\n";
			rep (i, 1, n - 1) cout << "1 "; cout << '\n';
		} else {
			cout << "No\n";
		}
		return ;
	}
	if (H >= 7 && H <= 11) {
		memset(dp, 0, sizeof dp);
		dp[3][3][0] = 1;
		rep (i, 1, n) A[i] = a[i - 1] ^ A[i - 1];
		rep (i, 1, m) B[i] = b[i - 1];
		rep (i, 3, n) {
			rep (j, 3, m - 1) rep (l, 0, 1) {
				if (!dp[i][j][l]) continue;
				for (int k = 1; k + i <= n; k += 3) {
					if ((A[i + k] ^ A[i]) == B[j + 1]) {
						if (k == 1 && l == 0) dp[i + k][j + 1][0] = 1, pr[i + k][j + 1][0] = {i, j, l};
						if (k != 1) dp[i + k][j + 1][1] = 1, pr[i + k][j + 1][1] = {i, j, l};
					}
				}
			}
		}
		if (dp[n][m][0] || dp[n][m][1]) {
			cout << "Yes\n";
			int x = n, y = m; int o = 0;
			if (dp[n][m][1]) o = 1; int cnt = 0;
			while (x != 3 && y != 3) {
				int nx = pr[x][y][o][0], ny = pr[x][y][o][1], z = pr[x][y][o][2];
				int len = x - nx;
				rep (i, 2, (len - 1) / 3) cout << "2 2 1 ";
				if (len > 3) cout << "2 2 ", cnt++;
				else break;
				x = nx, y = ny, o = z;
			}
			rep (i, 1, cnt) cout << "1 ";
			cout << '\n';
		} else {
			cout << "No\n";
		}
		return ;
	}
	dfs(0);
	if (bl) {
		cout << "Yes\n";
		for (auto to : ans) cout << to << ' '; cout << '\n';
	} else {
		cout << "No\n";
	}
}

signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
	int T; H = read(), T = read();
	while (T--) sol(); 
	return 0;
}
