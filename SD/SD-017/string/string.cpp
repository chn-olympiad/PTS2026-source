#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int id, T, n, k, s1[N], s2[N], a[N];
char c[N];
void solve () {
	cin >> n >> k;
	for (int i = 1; i <= n; ++i)
		cin >> c[i];
	if (id <= 3) {
		for (int i = n; i; --i)
			s1[n - i + 1] = s1[n - i] + (c[i] - '0') * (1 << (n - i));
		int ok = 0; 
		for (int m = n; m <= 15; ++m) {
			for (int i = 0; i < (1 << m); ++i) {
				for (int j = 1; j <= m; ++j)
					a[j] = i >> (j - 1) & 1;
				for (int j = m; j; --j)
					s2[m - j + 1] = s2[m - j] + a[j] * (1 << (m - j));
				int f1 = 0;
				for (int j = 1; j <= m - n + 1; ++j)
					if (((s2[j + n - 1] - s2[j - 1]) >> (j - 1)) == s1[n]) {
						f1 = 1;
						break;
					}
				if (!f1)
					continue; 
				int cnt = 0;
				for (int j = 1; j <= m; ++j)
					for (int l = j; l <= m; ++l) {
						if (l - j + 1 < n) {
							if ((((s2[l] - s2[j - 1]) >> (j - 1)) << (n - l + j - 1)) <= s1[n])
								++cnt;
						}
						else {
							if (((s2[l] - s2[j - 1]) >> (j - 1)) < (s1[n] << (l - j + 1 - n)))
								++cnt;
						}
					}
				if (cnt == k) {
					ok = 1;
					for (int j = 1; j <= m; ++j)
						cout << a[j];
					break;
				}
			}
			if (ok)
				break;
		}
		if (!ok)
			cout << "Impossible";
		cout << endl;
		return;
	}
	if (id <= 6) {
		int cnt = n * (n + 1) / 2 - 1;
		if (cnt > k) {
			cout << "Impossible" << endl;
			return;
		}
		if (cnt == k) {
			for (int i = 1; i <= n; ++i)
				cout << c[i] << " ";
			cout << endl;
			return;
		}
		int d1 = (k - cnt) / (n - 1);
		for (int i = 1; i <= n; ++i)
			s1[i] = s1[i - 1] + i;
		--s1[n];
		int minx = k, num;
		for (int i = 0; i <= d1; ++i) {
			int d2 = k - cnt - i * (n - 1), res = i;
			while (d2) {
				int pos = upper_bound(s1 + 1, s1 + n + 1, d2) - s1 - 1;
				d2 -= s1[pos], res += pos + 1;
			}
			if (res < minx)
				minx = res, num = i;
		}
		for (int i = n + 1; i <= n + num; ++i)
			c[i] = '0';
		int d2 = k - cnt - num * (n - 1), now = n + num;
		while (d2) {
			int pos = upper_bound(s1 + 1, s1 + n + 1, d2) - s1 - 1;
			d2 -= s1[pos], c[++now] = '1';
			for (int i = 1; i <= pos; ++i)
				c[++now] = '0';
		}
		for (int i = 1; i <= now; ++i)
			cout << c[i];
		cout << endl;
		return;
	}
	if (id <= 9) {
		int cnt = n * (n + 1) / 2 - 1;
		if (cnt > k) {
			cout << "Impossible" << endl;
			return;
		}
		if (cnt == k) {
			for (int i = 1; i <= n; ++i)
				cout << c[i] << " ";
			cout << endl;
			return;
		}
		int up, minx = k, frt, beh;
		for (int i = 1; i <= k; ++i) {
			int now = (n + 1 + n + i) * i / 2;
			if (cnt + now > k) {
				up = i - 1;
				break;
			}
		}
		for (int i = 0; i <= up; ++i) {
			int d2 = k - cnt - (n + 1 + n + i) * i / 2;
			int l = 0, r = k, res;
			while (l <= r) {
				int mid = (l + r) >> 1;
				if ((n + i + mid - 1 + n + i) * mid / 2 <= d2)
					res = mid, l = mid + 1;
				else
					r = mid - 1;
			}
			if ((n + i + res - 1 + n + i) * res / 2 != d2)
				continue;
			if (i + res < minx)
				minx = i + res, frt = i, beh = res;
		}
		if (minx == k) {
			cout << "Impossible" << endl;
			return;
		}
		for (int i = 1; i <= frt; ++i)
			cout << 0;
		for (int i = 1; i <= n; ++i)
			cout << 1;
		for (int i = 1; i <= beh; ++i)
			cout << 0;
		cout << endl;
	}
}
int main () {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> id >> T;
	while (T--)
		solve();
	return 0;
}
