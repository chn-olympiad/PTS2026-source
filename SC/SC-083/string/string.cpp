#include <iostream>
#define INF 1000000000
using namespace std;

int c, t, n, k, f[2001];
string s, ans;

bool check(string t) {
	int cnt = 0, f = 0, l = t.size();
	for (int i = 0; i < l; ++i) {
		string x;
		for (int j = i; j < l; ++j) {
			x += t[j], cnt += (x < s), f |= (x == s);
		}
	}
	return cnt == k and f;
}

void dfs(int r) {
	if (!r) {
		return;
	}
	for (int i = 1;; ++i) {
		int c = (i < n ? (i + 1) * i / 2 : (n - 1) * (2 * i - n + 2) / 2);
		if (f[r] == f[r - c] + 1 + i) {
			for (int j = 1; j <= i; ++j) {
				ans += '0';
			}
			ans += '1', dfs(r - c);
			return;
		}
	}
}

void init() {
	ans.clear();
	cin >> n >> k >> s;
}

void calculate() {
	if (k < n * (n - 1) / 2) {
		cout << "Impossible\n";
		return;
	}
	if (c <= 3) {
		for (int l = 1; l <= 15; ++l) {
			for (int S = 0; S < (1 << l); ++S) {
				string t;
				for (int i = 0; i < l; ++i) {
					t += (S >> i & 1) + '0';
				}
				if (check(t)) {
					cout << t << '\n';
					return;
				}
			}
		}
		cout << "Impossible\n";
		return;
	}
	if (c <= 6) {
		if (n == 1) {
			cout << "Impossible\n";
			return;
		}
		for (int i = 1; i <= k; ++i) {
			f[i] = INF;
			for (int j = 1;; ++j) {
				int c = (j < n ? (j + 1) * j / 2 : (n - 1) * (2 * j - n + 2) / 2);
				if (c > i) {
					break;
				}
				f[i] = min(f[i], f[i - c] + 1 + j);
			}
		}
		dfs(k);
		ans.pop_back(), cout << ans << '\n';
		return;
	}
}

void solve() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> c >> t;
	while (t--) {
		init(), calculate();
	}
}

int main() {
	solve();
	return 0;
}