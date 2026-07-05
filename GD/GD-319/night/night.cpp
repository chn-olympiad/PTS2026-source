#include <bits/stdc++.h>
int _c;
namespace GD319 {
using namespace std;
#define fi first
#define se second
typedef long long ll;
const int maxn = 288;
int n, m, a[maxn], b[maxn];
int tmp[maxn * 3];
int ml[maxn], mr[maxn];
void mian() {
	cin >> n >> m;
	int sa = 0, sb = 0;
	for (int i = 1; i <= n; ++i)
		cin >> a[i], sa ^= a[i];
	for (int i = 1; i <= m; ++i)
		cin >> b[i], sb ^= b[i];
	if (sa ^ sb) {
		cout << "No\n";
		return;
	}
	if (n == m) {
		for (int i = 1; i <= n; ++i)
			if (a[i] ^ b[i]) {
				cout << "No\n";
				return;
			}
		cout << "Yes\n\n";
		return;
	}
	if (m == 1) {
		cout << "Yes\n";
		for (int i = n - m; i >= 1; --i)
			cout << "1 ";
		cout << '\n';
		return;
	}
	if (7 <= _c && _c <= 11) {
		int i = 4, j = 4, s;
		bool be = 0;
		for (int r; i <= m; ++i) {
			if (j > n) {
				cout << "No\n";
				return;
			}
			ml[i] = j;
			r = j, s = a[j];
			if (be) {
				if (r < n) s ^= a[++r];
				else {
					cout << "No\n";
					return;
				}
			}
			while (r < n && s ^ b[i])
				s ^= a[++r];
			if (s ^ b[i] || (r - j) % 3) {
				cout << "No\n";
				return;
			}
			mr[i] = r;
			if (j ^ r) be = 1;
			j = r + 1;
		}
		if ((n - j + 1) % 3) {
			cout << "No\n";
			return;
		}
		s = 0;
		for (int i = j; i <= n; ++i)
			s ^= a[i];
		if (s) {
			cout << "No\n";
			return;
		}
		cout << "Yes\n";
		j = n - j + 1;
		while (j) {
			cout << "2 2 1 ";
			j -= 3;
		}
		for (int i = m; i >= 1; --i) {
			if (mr[i] == ml[i]) break;
			j = (mr[i] - ml[i]) / 3 - 1;
			cout << "2 2 ";
			while (j--)
				cout << "1 2 2 ";
		}
		for (int i = m; i >= 1; --i) {
			if (mr[i] == ml[i]) break;
			cout << "1 ";
		} cout << '\n';
		return;
	}
	int N = n - m;
	for (int S = (1 << N) - 1; ~S; --S) {
		int l = n + 1, r = n + n;
		for (int i = 1; i <= n; ++i)
			tmp[n + i] = a[i];
		for (int i = 0; i < N; ++i)
			if (S >> i & 1) {
				tmp[++r] = tmp[l] ^ tmp[l + 1], l += 2;
			} else {
				tmp[--l] = tmp[r] ^ tmp[r - 1], r -= 2;
			}
		bool ok = 1;
		for (int i = 0; ok && i < m; ++i)
			ok &= (tmp[l + i] == b[1 + i]);
		if (ok) {
			cout << "Yes\n";
			for (int i = 0; i < N; ++i)
				cout << (S >> i & 1 ? 1 : 2) << ' ';
			cout << '\n';
			return;
		}
	}
	cout << "No\n";
}
} using namespace GD319;
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false),
	cin.tie(nullptr), cout.tie(nullptr);
	int T = 1;
	cin >> _c >> T;
	while (T--) mian();
	return 0;
}

