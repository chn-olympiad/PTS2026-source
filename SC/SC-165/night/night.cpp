#include <iostream>
#include <stack>

using namespace std;

constexpr int N = 255;
stack<int> sans;
int n, m, a[N << 1], b[N];

bool dfs(int l, int r) {
	if (r - l + 1 == m) {
		for (int i = 1; i <= m; i++)
			if (b[i] != a[l + i - 1]) return false;
		return true;
	}
	int t = a[r + 1];
	a[r + 1] = a[l] ^ a[l + 1];
	if (dfs(l + 2, r + 1))
		return sans.push(1), true;
	a[r + 1] = t;
	t = a[l - 1];
	a[l - 1] = a[r] ^ a[r - 1];
	if (dfs(l - 1, r - 2))
		return sans.push(2), true;
	a[l - 1] = t;
	return false;
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int kase, T;
	cin >> kase >> T;
	while (T --> 0) {
		cin >> n >> m;
		for (int i = 1; i <= n; i++) cin >> a[i];
		for (int i = 1; i <= m; i++) cin >> b[i];
		if (kase <= 2) {
			for (int i = 1; i <= n; i++) a[n + i] = a[i];
			if (dfs(n + 1, n + n)) {
				cout << "Yes" << endl;
				while (!sans.empty()) {
					cout << sans.top() << ' ';
					sans.pop();
				}
				cout << endl;
			} else cout << "No" << endl;
		} else if (kase == 3) {
			for (int i = 1; i <= n; i++) a[i + 1] ^= a[i];
			if (a[n] == b[1]) {
				cout << "Yes" << endl;
				for (int i = 1; i < n; i++) cout << 1 << ' ';
				cout << endl;
			} else cout << "No" << endl;
		}
	}
	return 0;
}
