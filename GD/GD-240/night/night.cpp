#include <bits/stdc++.h>
#define rep(i,j,k) for (int i = (j); i <= (k); i++)
#define rrep(i,j,k) for (int i = (j; i >= (k); i--)
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair<int, int>;

int a[505], b[255];

void solve() {
	int n, m;
	cin >> n >> m;
	rep(i, 1, n) {
		cin >> a[i];
		a[i+n] = a[i];
	} 
	rep(i, 1, m) {
		cin >> b[i];
	}
	rep(k, 1, n) {
		int j = 1, cur = 0;
		rep(i, k, k+n-1) {
			cur ^= a[i];
			if (j <= m && cur == b[j]) {
				j++, cur = 0;
			}
		}
		if (j == m+1 && cur == 0) {
			cout << "Yes" << endl;
			rep(_, 1, n-m) cout << "1 ";
			cout << endl;
			return;
		}
	}
	cout << "No" << endl;
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c, T;
	cin >> c >> T;
	while (T--) {
		solve();
	}
}
