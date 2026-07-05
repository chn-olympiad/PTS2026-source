#include<iostream>
#include<cstring>
//#include<bits/extc++.h>
using namespace std;
int c, t, n, m, a[1005], b[1005];
bool Exit = 0;
void Dfs(int Idx, short S) {
	if (Exit) return ;
	if (Idx > n - m) {
		int c[1005];
		for (int i = 500; i <= 499 + n; i++) c[i] = a[i - 499];
		int l = 500, r = 499 + n;
		for (int i = 0; i < n - m; i++) {
			if ((S >> i) % 2) {
				c[--l] = c[r] ^ c[r-1], r -= 2;
			} else {
				c[++r] = c[l] ^ c[l+1], l += 2;
			}
		}
		//cout << c[l] << ' ';
		bool T = 1;
		for (int i = 1; i <= m; i++) {
			if (b[i] != c[l - 1 + i]) T = 0;
		}
		if (T == 1) {
			cout << "Yes\n";
			for (int i = 0; i < n - m; i++) {
				cout << ((S >> i) % 2 + 1) << ' ';
			}
			cout << '\n';
			Exit = 1;
		}
		return ;
	}
	Dfs(Idx + 1, (S << 1) + 1);
	Dfs(Idx + 1, (S << 1));
}
signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin >> c >> t;
	while (t--) {
		Exit = 0;
		cin >> n >> m;
		for (int i = 1; i <= n; i++) cin >> a[i];
		for (int i = 1; i <= m; i++) cin >> b[i];
		if (c == 1 || c == 2 || c == 0) {
			Dfs(1, 0);
			if (!Exit) cout << "No\n";
		} else {
			cout << "Yes\n";
			for (int i = 1; i <= n - m; i++) {
				cout << ((i + m - n + 321311 + a[i] + b[i]) % 2 + 1) << ' ';
			}
			cout << '\n';
		}
		
	}
	return 0;
}
