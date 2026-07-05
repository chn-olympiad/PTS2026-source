#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 250 + 5;

int n, m, k, t, c;
int a[maxn], b[maxn];
int q[maxn * 3], st, ed;

void solve() {
	for (int k = 0, ED = 1 << (n - m); k < ED; ++k) {
		st = n + 1, ed = n * 2;
		for (int i = 1; i <= n; ++i) q[st + i - 1] = a[i];
		for (int i = 0; i < n - m; ++i) {
			if ((k >> i) & 1) {
				int x = q[ed--];
				int y = q[ed--];
				q[--st] = x ^ y; 
			} else {
				int x = q[st++];
				int y = q[st++];
				q[++ed] = x ^ y; 
			}
		}
		bool ok = 1;
		for (int i = 1; i < m; ++i) {
			if (q[st + i - 1] != b[i]) {
				ok = 0; break;
			}
		}
		if (ok) {
			cout << "Yes\n";
			for (int i = 0; i < n - m; ++i)
				cout << 1 + ((k >> i) & 1) << ' ';
			cout << '\n';
			return;
		}
	}
	cout << "No\n";
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr); cout.tie(nullptr);
	
	cin >> c >> t;
	while (t--) {
		cin >> n >> m;
		for (int i = 1; i <= n; ++i) cin >> a[i];
		for (int i = 1; i <= m; ++i) cin >> b[i];
		if (m == 1) {
			int sum = 0;
			for (int i = 1; i <= n; ++i) sum ^= a[i];
			if (sum == b[1]) {
				cout << "Yes\n";
				for (int i = 0; i < n - m; ++i) cout << "1 ";
				cout << '\n';
			} else {
				cout << "No\n";
			}
		} else if (n - m <= 16) {
			solve();
		} else {
			cout << "No\n";
		}
	}
	
	cout.flush();
	fclose(stdin); fclose(stdout);
	return 0;
}
