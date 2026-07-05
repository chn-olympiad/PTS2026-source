#include <bits/stdc++.h>
int _c;
namespace GD319 {
using namespace std;
#define fi first
#define se second
typedef long long ll;
const int maxn = 2e2 + 20, maxk = 3e3 + 20;
int n, k;
string A, now;
bool a[maxn];
int sum;
int f0[maxk], pre0[maxk];
int anlen;
bool dfs(int x, bool p) {
	if (x == anlen) {
		int t = 0;
		for (int i = 0; i < anlen; ++i)
			for (int j = i; j < anlen; ++j) {
				if (now.substr(i, j - i + 1) < A)
					++t;
			}
		return t == k;
	}
	if (p || anlen - x > n) {
		now += '0';
		if (dfs(x + 1, p)) return 1;
		now.back() = '1';
		if (dfs(x + 1, p)) return 1;
		now.pop_back();
	}
	if (!p) {
		now += A;
		if (dfs(x + n, 1)) return 1;
		now = now.substr(0, now.size() - n);
	}
	return 0;
}
void mian() {
	cin >> n >> k >> A;
	sum = 0;
	for (int i = 1; i <= n; ++i) {
		a[i] = (A[i - 1] == '1');
		sum += a[i];
	}
	if (sum == 0) {
		int t = ((n + 1) * n >> 1) - 1;
		if (k < t || n == 1) {
			cout << "Impossible\n";
			return;
		}
		memset(f0, 0x3f, sizeof f0);
		f0[0] = 0;
		for (int i = 1, t; i < maxk; ++i) {
			for (int j = 1; (j * (j + 1) >> 1) <= i && j < n; ++j) {
				t = f0[i - (j * (j + 1) >> 1)] + j + 1;
				if (t <= f0[i])
					f0[i] = t, pre0[i] = j;
			}
		}
		k -= t;
		int x = 0, bev = f0[k];
		for (int i = 1, t; i * (n - 1) <= k; ++i) {
			t = f0[k - i * (n - 1)] + i;
			if (bev >= t)
				bev = t, x = i;
		}
		for (int i = n + x; i >= 1; --i)
			cout << '0';
		x = k - x * (n - 1);
		while (x) {
			cout << '1';
			for (int i = pre0[x]; i >= 1; --i)
				cout << '0';
			x -= (pre0[x] * (pre0[x] + 1) >> 1);
		}
		cout << '\n';
		return;
	}
	int t = 0;
	for (int i = 0; i < n; ++i)
		for (int j = i; j < n; ++j) {
			if (A.substr(i, j - i + 1) < A)
				++t;
		}
	if (k < t) {
		cout << "Impossible\n";
		return;
	} else if (k == t) {
		cout << A << '\n';
		return;
	}
	now = "";
	for (anlen = n + 1; ; ++anlen) {
		now.reserve(anlen);
		if (dfs(0, 0)) break;
	}
	cout << now << '\n';
}
} using namespace GD319;
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false),
	cin.tie(nullptr), cout.tie(nullptr);
	int T = 1;
	cin >> _c >> T;
	while (T--) mian();
	return 0;
}

