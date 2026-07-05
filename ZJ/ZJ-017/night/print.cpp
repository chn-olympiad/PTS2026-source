#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

const int N = 255;

int c, T, n, m;

inline void print(vector<int> x) {
	if (x.size() != 2) {
		return;
	}
	cerr << "|";
	for (auto u: x) {
		cerr << " ";
		for (int i = 0; i < n; ++i) {
			if (u & (1 << i)) {
				cerr << i << " ";
			}
		}
		cerr << "|";
	}
	cerr << "\n\n";
}

inline bool bfs(vector<int> a, vector<int> b, vector<int> &res) {
	set<vector<int>> S;
	map<vector<int>, vector<int>> mp;
	queue<vector<int>> q;
	q.emplace(a);
	while (!q.empty()) {
		vector<int> x = q.front();
		q.pop();
		print(x);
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

inline void solve() {
	cin >> n >> m;
	vector<int> a(n), b(m);
	for (int i = 0; i < n; ++i) {
		cin >> a[i];
	}
	for (int i = 0; i < m; ++i) {
		cin >> b[i];
	}
	if (m == 1) {
		int sum = 0;
		for (int i = 0; i < n; ++i) {
			sum ^= a[i];
		}
		if (sum == b[0]) {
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
		if (bfs(a, b, S)) {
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
