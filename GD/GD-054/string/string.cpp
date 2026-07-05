#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 2005;
int cas, twt, n, k;
int a[N];
char ch;
int get(int s, int d) {
	return (s >> (d - 1)) & 1;
} 
bool check(int s, int m) {
	bool flg = 0;
	for (int l = 1; l <= m - n + 1; l++) {
		bool fl = 1;
		for (int i = 1; i <= n; i++) {
			if (get(s, l + i - 1) != a[i]) {
				fl = 0; break;
			}
		}
		if (fl) {flg = 1; break; }
	}
	if (!flg) return 0;
	int cnt = 0;
	for (int l = 1; l <= m; l++) {
		int fl = -1;
		for (int r = l; r <= m and fl != 0 and cnt <= k; r++) {
			if (fl == 1) {cnt++; continue; }
			if (fl == -1 and get(s, r) != a[r - l + 1]) {
				if (get(s, r) < a[r - l + 1]) {
					fl = 1, cnt++;
				} else {
					fl = 0; 
				}
			}
			if (fl == -1 and n > r - l + 1) cnt++;
			if (fl == -1 and n == r - l + 1) break;
		}
	}
	return cnt == k;
}
void solve1() {
	for (int len = n + 1; len <= 15; len++) {
		for (int s = 0; s < (1 << len); s++) {
			if (check(s, len)) {
				for (int i = 0; i < len; i++, s >>= 1) {
					cout << (s & 1);
				}
				cout << '\n';
				return ;
			}
		}
	}
	cout << "Impossible\n";
	return ;
}
int f[N], to[N];
int work(int k) {
	if (k == 0) return 0;
	for (int i = 0; i <= k; i++) {
		f[i] = 1e9;
	}
	f[0] = 0;
	for (int i = 1; i * (i + 1) / 2 <= k; i++) {
		int val = i * (i + 1) / 2;
		for (int j = val; j <= k; j++) {
			f[j] = min(f[j], f[j - val] + i + 1);
		}
	} 
	return f[k];
}
void print(int k) {
	if (k == 0) return ;
	for (int i = 0;i <= k; i++) {
		f[i] = 1e9;
	}
	f[0] = 0;
	for (int i = 1; i * (i + 1) / 2 <= k; i++) {
		int val = i * (i + 1) / 2;
		for (int j = val; j <= k; j++) {
			int res = f[j - val] + i + 1;
			if (res < f[j]) {
				f[j] = res;
				to[j] = i;
			}
		}
	} 
	int pos = k;
	while (pos) {
		for (int i = 1; i <= to[pos]; i++) cout << '0';
		cout << '1';
		pos -= to[pos] * (to[pos] + 1) / 2; 
	}
}
void solve2(int k) {
	if (n == 1) {
		cout << "Impossible\n";
		return ;
	}
	int minlen = work(k), minn = 0;
	for (int i = 1; i <= k / (n - 1); i++) {
		int val = work(k - i * (n - 1)) + i;
		if (val < minlen) {
			minlen = val, minn = i;
		}
	}
	print(k - minn * (n - 1));
	for (int i = 1; i <= n + minn; i++) cout << '0';
	cout << '\n';
}
void solve() {
	cin >> n >> k;
	int ans = 0;
	for (int i = 1; i <= n; i++) {
		cin >> ch, a[i] = ch - '0';
	}
	for (int l = 1; l <= n; l++) {
		for (int r = l; r <= n; r++) {
			if (l == 1 and r == n) continue;
			bool fl = 1;
			for (int i = 1; i <= r - l + 1; i++) {
				if (a[l + i - 1] != a[i]) {
					if (a[l + i - 1] < a[i]) fl = 1;
					else fl = 0;
					break;
				}
			}
			ans += fl;
		}
	}
	if (ans > k) {
		cout << "Impossible\n";
		return ;
	}
	if (ans == k) {
		for (int i = 1; i <= n; i++) cout << a[i];
		cout << '\n';
		return ;
	}
	if (cas <= 3) return solve1();
	else if (4 <= cas and cas <= 6) return solve2(k - ans);
	else cout << "Impossible\n";
}
signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> cas >> twt;
	while (twt--) solve();
}
