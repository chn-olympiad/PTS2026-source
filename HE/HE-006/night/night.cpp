#include<bits/stdc++.h>

using namespace std;
#define ll long long
const int maxn = 1e3 + 5;
ll a[maxn], b[maxn], m;
int res[maxn], st, ed;

inline bool dfs(int cnt, int l, int r, int L, int R) {
	if (cnt == 0) {
		for (register int i = 0; i * 2 < m; ++i) {
			if (a[l + i] != b[L + i] || a[R - i] != b[R - i]) {
				return false;
			}
		}
		return true;
	} else {
		int tmp = a[r + 1];
		a[r + 1] = a[l] ^ a[l + 1];
		res[++ed] = 1;
		bool flag = dfs(cnt - 1, l + 2, r + 1, L, R);
		a[r + 1] = tmp;
		if (flag) {
			return flag;
		}
		--ed;
		res[++ed] = 2;
		tmp = a[l - 1];
		a[l - 1] = a[r] ^ a[r - 1];
		flag = dfs(cnt - 1, l - 1, r - 2, L, R);
		a[l - 1] = tmp;
		if (!flag) {
			--ed;
		}
		return flag;
	}
}
int cnt1[55], cnt2[55];
void coder() {
	int c, T;
	cin >> c >> T;
	if (c == 3) {
		while (T--) {
			int n, m;
			cin >> n >> m;
			ll x = 0, y;
			for (int i = 1; i <= n; ++i) {
				ll t;
				cin >> t;
				x ^= t;
			}
			cin >> y;
			if (x == y) {
				cout << "Yes\n" << x << '\n';
			} else {
				cout << "No\n";
			}
		}
		return;
	} else if (c <= 2 || (17 <= c && c <= 19)) {
		while (T--) {
			int l = 251, r = 250, L = 251, R = 250;
			int n;
			cin >> n >> m;
			for (int i = 1; i <= n; ++i) {
				cin >> a[++r];
			}
			for (int i = 1; i <= m; ++i) {
				cin >> b[++R];
			}
			st = 1, ed = 0;
			if (dfs(n - m, l, r, L, R)) {
				cout << "Yes\n";
				while (st <= ed) {
					cout << res[st] << ' ';
					++st;
				}
				cout << '\n';
			} else {
				cout << "No\n";
			}
		}	
	} else {
		while (T--) {
			int n, m;
			cin >> n >> m;
			for (int i = 1; i <= n; ++i) {
				ll x;
				cin >> x;
				for (ll j = 31; j >= 0; --j) {
					if (x & (1ll << j)) {
						++cnt1[j];
					}
				}
			}
			for (int i = 1; i <= m; ++i) {
				ll x;
				cin >> x;
				for (ll j = 31; j >= 0; --j) {
					if (x & (1ll << j)) {
						++cnt2[j];
					}
				}
			}
			bool flag = true;
			for (int j = 0; j <= 31; ++j) {
				if (cnt1[j] % 2 != cnt2[j] % 2) {
					flag = false;
				}
				cnt1[j] = 0;
				cnt2[j] = 0;
			}
			if (flag) {
				cout << "Yes\n";
				for (int i = 1; i <= n - m; ++i) {
					cout << 1 << " ";
				}
				cout << "\n";
			} else {
				cout << "No\n";
			}	
		}
	}
	
} 

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);

	coder();
	
	return 0;
}
