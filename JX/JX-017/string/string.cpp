#include <bits/stdc++.h>
using namespace std;
#define lowbit(i) (i & (-i))
#define eb emplace_back
typedef unsigned long long ull;
typedef long long ll;
const int N = 205;
int n, k; char s[N], t[N * 20], fi[N * 20]; int ans;
inline void find(int m) {
	int res = 0; for (int i = 1; i <= m; ++ i) res += min(i, n - 1), t[i] = '0';
	int l = m; if (res > k) return ;
	if (res < k) { t[++ l] = '1'; int pr = 1;
		while (res < k) if (res + pr <= k) { t[++ l] = '0', res += pr; pr ++; if (res < k && pr == n - 1) t[++ l] = '1', pr = 1; } else t[++ l] = '1', pr = 1;
	}
	if (ans > l) { ans = l; for (int i = 1; i <= l; ++ i) fi[i] = t[i]; }
}
int c;
inline void solve() {
	cin >> n >> k; bool fl = 1, fl1 = 1; ans = n * 114;
	for (int i = 1; i <= n; ++ i) cin >> s[i], fl &= s[i] == '0', fl1 &= s[i] == '1';
	if (c <= 3) {
		for (int l = n; l <= 15; ++ l) {
			for (int S = 0; S < (1 << l); ++ S) {
				for (int j = 0; j < l; ++ j) t[j + 1] = '0' + ((S >> j) & 1);
				bool f = 0; for (int i = 0; i + n <= l; ++ i) {
					bool fl = 1; for (int j = 1; j <= n; ++ j) if (s[j] != t[i + j]) { fl = 0; break;} f |= fl;
				} int cnt = 0; if (f) {
					for (int i = 0; i < l; ++ i) for (int j = 1; j <= n && i + j <= l; ++ j) { if (s[j] < t[i + j]) break; if (s[j] == t[i + j]) cnt += (j != n); else { cnt += (l - i - j + 1); break; } }
					if (cnt == k) { for (int i = 1; i <= l; ++ i) cout << t[i]; cout << '\n'; return ; }
				}
			}
		}
		cout << "Impossible\n";
		return ;
	} else if (fl) {
		if (n == 1) { if (k) cout << "Impossible\n"; else cout << "0\n";}
		else {
			int res = 0;
			for (int i = 1; i <= n; ++ i) res += n - i;
			if (res > k) { cout << "Impossible\n"; return ;} int m = n; find(n);
			while (res + n - 1 <= k) res += n - 1, find(++ m);
			for (int i = 1; i <= ans; ++ i) cout << fi[i];
			cout << '\n';
		}
		return ;
	}
	cout << "Impossible\n";
	/*
		Impossible for me!!!
	*/
}
signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(nullptr);
	int T; cin >> c >> T; while (T --) solve();
}