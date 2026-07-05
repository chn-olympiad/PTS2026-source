#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
constexpr int N = 255;
int C, n, m, a[N * 3], b[N * 3];
int k, opr[N]; 
bool dfs(int l, int r) {
	if (r - l + 1 == m) {
		for (int i = 1; i <= m; i++)
			if (b[i] != a[l + i - 1])
				return 0;
		return 1;
	}
	int z = a[r + 1];
	a[r + 1] = a[l] ^ a[l + 1];
	if (dfs(l + 2, r + 1)) {
		opr[++k] = 1;
		return 1;
	}
	a[r + 1] = z;
	z = a[l - 1];
	a[l - 1] = a[r] ^ a[r - 1];
	if (dfs(l - 1, r - 2)) {
		opr[++k] = 2;
		return 1;
	}
	a[l - 1] = z;
	return 0;
}
void work() {
	cin >> n >> m;
	int L = n + 1, R = n + n;
	int sum = 0;
	for (int i = 1; i <= 3 * n; i++)
		a[i] = 0;
	for (int i = L; i <= R; i++)
		cin >> a[i], sum ^= a[i];
	for (int i = 1; i <= m; i++)
		cin >> b[i], sum ^= b[i];
	if (sum) {
		cout << "No\n";
		return ;
	}
	if (m == 1) {
		cout << "Yes\n";
		for (int i = 1; i < n; i++)
			cout << "1 ";
		cout << '\n';
		return ;
	}
	if (C <= 2) {
		k = 0;
		if (dfs(L, R)) {
			cout << "Yes\n";
			while (k) {
				cout << opr[k--] << ' ';
			}
			cout << '\n';
		} else {
			cout << "No\n";
		}
		return ;
	}
	cout << "No\n";
}
int main() {
	cin.tie(0)->sync_with_stdio(0);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int T;
	cin >> C >> T;
	while (T--)
		work();
	return 0;
}
