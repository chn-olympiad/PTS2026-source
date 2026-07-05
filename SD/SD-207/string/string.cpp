#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int c, t;
int n, m;
string s;
int f[2005][2005][2], g[2005];
array<int, 3> pre[2005][2005][2];

bool chmin(int &x, int y) {
	if (x > y) return x = y, 1;
	return 0;
}

void solve() {
	cin >> n >> m >> s;
	
	bool zero = true;
	for (char c : s) zero &= c == '0';
	
	if (c <= 3) {
		for (int len = 1; len <= 15; len ++) {
			for (int i = 0; i < 1 << len; i ++) {
				string t;
				for (int j = 0; j < len; j ++)
					t += char((i >> j & 1) + '0');
				bool ok = false;
				for (int j = 0; j + (int)s.size() <= len; j ++)
					if (t.substr(j, s.size()) == s) {
						ok = true;
						break;
					}
				if (ok) {
					vector<string> S;
					int cnt = 0;
					for (int j = 0; j < len; j ++)
						for (int k = j; k < len; k ++)
							cnt += t.substr(j, k - j + 1) < s;
					if (cnt == m) {
						cout << t << '\n';
						return;
					}
				}
			}
		}
		cout << "Impossible\n";
	} else if (zero) {
		memset(g, 0, sizeof g);
		for (int i = 1; i <= 2000; i ++)
			for (int j = 1; j <= min(n - 1, i); j ++)
				g[i] += i - j + 1;
		memset(f, 0x3f, sizeof f);
		f[0][0][0] = 0;
		for (int i = 1; i <= 2000; i ++)
			for (int j = 0; j <= m; j ++) for (int k : {0, 1}) {
				if (chmin(f[i][j][k], f[i - 1][j][k])) pre[i][j][k] = {i - 1, j, k};
				if (j + g[i] <= m && chmin(f[i][j + g[i]][k | (i >= n)], f[i - 1][j][k] + i + 1))
					pre[i][j + g[i]][k | (i >= n)] = {i - 1, j, k};
				if (j + g[i] <= m && chmin(f[i][j + g[i]][k | (i >= n)], f[i][j][k] + i + 1))
					pre[i][j + g[i]][k | (i >= n)] = {i, j, k};
			}
		
		if (f[2000][m][1] >= 1E9) {
			cout << "Impossible\n";
			return;
		}
		array<int, 3> msk = {2000, m, 1};
		string res;
		while (msk[0]) {
			int x = msk[0], y = msk[1], z = msk[2];
			if (y != pre[x][y][z][1]) {
				for (int i = 1; i <= x; i ++)
					res += '0';
				res += '1';
			}
			msk = pre[x][y][z];
		}
		res.pop_back();
		cout << res << '\n';
	}
}

int main() {
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);
	
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);

	cin >> c >> t;
	
	while (t -- ) solve();

	return 0;
}
