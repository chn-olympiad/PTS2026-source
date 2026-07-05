#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

const int N = 255;

int c, T, n, m, a[N], b[N];

inline bool bfs(vector<int> a, vector<int> b, vector<int> &res) {
	set<vector<int>> S;
	map<vector<int>, vector<int>> mp;
	queue<vector<int>> q;
	q.emplace(a);
	while (!q.empty()) {
		vector<int> x = q.front();
		q.pop();
		if (x == b) {
			res = mp[x];
			return 1;
		}
		int n = x.size();
		if (n == 1) {
			continue;
		}
		{
			vector<int> y = x;
			int s = y[n - 2] ^ y[n - 1];
			for (int i = n - 2; i; --i) {
				y[i] = y[i - 1];
			}
			y[0] = s;
			y.pop_back();
			if (!mp.count(y)) {
				q.emplace(y);
				mp[y] = mp[x];
				mp[y].emplace_back(2);
			}
		}
		{
			vector<int> y = x;
			int s = y[0] ^ y[1];
			for (int i = 0; i < n - 2; ++i) {
				y[i] = y[i + 2];
			}
			y[n - 2] = s;
			y.pop_back();
			if (!mp.count(y)) {
				q.emplace(y);
				mp[y] = mp[x];
				mp[y].emplace_back(1);
			}
		}
	}
	return 0;
}

int dp[N][N];

inline void solve() {
	cin >> n >> m;
	vector<int> x(n), y(m);
	for (int i = 0; i < n; ++i) {
		cin >> x[i];
	}
	for (int i = 0; i < m; ++i) {
		cin >> y[i];
	}
	if (m == 1) {
		int sum = 0;
		for (int i = 0; i < n; ++i) {
			sum ^= x[i];
		}
		if (sum == y[0]) {
			cout << "Yes\n";
			if (n == 1) {
				cout << "\n";
			} else {
				for (int i = 2; i <= n; ++i) {
					cout << 1 << " \n"[i == n];
				}
			}
		} else {
			cout << "No\n";
		}
		return;
	}
	if (n <= 16 && m <= 16) {
		vector<int> S;
		if (bfs(x, y, S)) {
			cout << "Yes\n";
			if (n == m) {
				cout << "\n";
			}
			for (int i = 0; i < n - m; ++i) {
				cout << S[i] << " \n"[i == n - m - 1];
			}
		} else {
			cout << "No\n";
		}
		return;
	}
	for (int i = 1; i <= n; ++i) {
		a[i] = x[i - 1];
		a[i] ^= a[i - 1];
	}
	for (int i = 1; i <= m; ++i) {
		b[i] = y[i - 1];
	}
	memset(dp, 0, sizeof(dp));
	dp[3][3] = 1;
	for (int i = 4; i <= m; ++i) {
		for (int j = 3; j <= n; ++j) {
			if (!dp[i - 1][j]) {
				continue;
			}
			int st = j + 1;
			if (j != i - 1) {
				st += 3;
			}
			for (int k = st; k <= n; k += 3) {
				if ((a[k] ^ a[j]) == b[i]) {
					dp[i][k] = 1;
				}
			}
		}
	}
	if (!dp[m][n]) {
		cout << "No\n";
		return;
	}
	cout << "Yes\n";
	if (n == m) {
		cout << "\n";
		return;
	}
	vector<int> s;
	for (int i = m, j = n; i > 3; --i) {
		for (int k = j; k > 3; k -= 3) {
			if (k == j && i != j) {
				continue;
			}
			if (dp[i - 1][k - 1] && (a[j] ^ a[k - 1]) == b[i]) {
				j = k - 1;
				break;
			}
		}
		s.emplace_back(j);
	}
	s.emplace_back(2);
	s.emplace_back(1);
	s.emplace_back(0);
	vector<int> ans;
	int cnt = 0;
	for (int i = m, pos = n; i; --i) {
		int p = s[m - i];
		if (pos - p == 1) {
			pos = p;
			continue;
		}
		while (pos - p > 4) {
			ans.emplace_back(2);
			ans.emplace_back(2);
			ans.emplace_back(1);
			pos -= 3;
		}
		ans.emplace_back(2);
		ans.emplace_back(2);
		++cnt;
		pos = p;
	}
	while (cnt--) {
		ans.emplace_back(1);
	}
	for (int i = 0; i < n - m; ++i) {
		cout << ans[i] << " \n"[i == n - m - 1];
	}
}

int main() {
	assert(freopen("night.in", "r", stdin));
	assert(freopen("night.out", "w", stdout));
	cin.tie(nullptr) -> sync_with_stdio(false);
	cin >> c >> T;
	while (T--) {
		solve();
	}
	return 0;
}
