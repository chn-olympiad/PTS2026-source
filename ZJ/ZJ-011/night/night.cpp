#include <bits/stdc++.h>
#define INF 0x3f3f3f3f
#define INF_LL 0x3f3f3f3f3f3f3f3f
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 250 + 5, M = 750 + 5;

int n, m;
int a[N], b[N];

namespace case1 {
	int c[M];
	int stk[N], tp;
	bool dfs(int l, int r) {
		if (r - l + 1 == m) {
			for (int i = 1; i <= m; ++i) {
				if (c[l + i - 1] ^ b[i]) {
					return 0;
				}
			}
			cout << "Yes\n";
			for (int i = 1; i <= tp; ++i) {
				cout << stk[i] << ' ';
			}
			cout << '\n';
			return 1;
		}
		int tmp;
		tmp = c[r + 1];
		c[r + 1] = c[l] ^ c[l + 1];
		stk[++tp] = 1;
		if (dfs(l + 2, r + 1)) {
			return 1;
		}
		c[r + 1] = tmp;
		--tp;

		tmp = c[l - 1];
		c[l - 1] = c[r] ^ c[r - 1];
		stk[++tp] = 2;
		if (dfs(l - 1, r - 2)) {
			return 1;
		}
		c[l - 1] = tmp;
		--tp;

		return 0;
	}
	void solve() {
		for (int i = n + 1; i <= (n << 1); ++i) {
			c[i] = a[i - n];
		}
		tp = 0;
		if (dfs(n + 1, (n << 1))) {
			return ;
		}
		cout << "No\n";
	}
}

namespace case2 {
	void solve() {
		int num = 0;
		for (int i = 1; i <= n; ++i) {
			num ^= a[i];
		}
		if (num == b[1]) {
			cout << "Yes\n";
			for (int i = 1; i < n; ++i) {
				cout << 1 << ' ';
			}
			cout << '\n';
		}
		else {
			cout << "No\n";
		}
	}
}

int main() {
	assert(freopen("night.in", "r", stdin));
	assert(freopen("night.out", "w", stdout));
	
	cin.tie(0), cout.tie(0);
	ios::sync_with_stdio(0);

	int c, T;
	cin >> c >> T;
	while (T--) {
		cin >> n >> m;
		for (int i = 1; i <= n; ++i) {
			cin >> a[i];
		}
		for (int i = 1; i <= m; ++i) {
			cin >> b[i];
		}
		if (m == 1) {
			case2::solve();
		}
		else {
			case1::solve();
		}
	}

	return 0;
}