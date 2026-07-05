#include <bits/stdc++.h>
using namespace std;

const int N = 255;

int tc, T;

int n, m, L, R, a[N * 3], b[N], op[N];

bool can;

void dfs(int nop) {
	if (nop == n - m) {
		for (int i = L; i <= R; i ++) {
			if (b[i - L + 1] != a[i]) return;
		}
		can = true;
		cout << "Yes\n";
		for (int i = 1; i <= n - m; i ++) cout << op[i] << " ";
		cout << "\n";
		return;
	}
	int pR1 = a[R + 1];
	a[R + 1] = a[L] ^ a[L + 1];
	R ++, L += 2;
	op[nop + 1] = 1;
	if (!can) dfs(nop + 1);
	R --, L -= 2;
	a[R + 1] = pR1;
	
	int pL1 = a[L - 1];
	a[L - 1] = a[R] ^ a[R - 1];
	L --, R -= 2;
	op[nop + 1] = 2;
	if (!can) dfs(nop + 1);
	L ++, R += 2;
	a[L - 1] = pL1;
}

void process() {
	
	cin >> n >> m;
	for (int i = 1; i <= n; i ++) cin >> a[n + i];
	for (int i = 1; i <= m; i ++) cin >> b[i];
	L = n + 1, R = n * 2;
	if (m == 1) {
		int allxor = 0;
		for (int i = L; i <= R; i ++) allxor ^= a[i];
		if (allxor != b[1]) {
			cout << "No\n";
		} else {
			cout << "Yes\n";
			for (int i = 1; i <= n - m; i ++) cout << "1 ";
			cout << "\n";
		}
		return;
	}
	can = false;
	dfs(0);
	if (!can) cout << "No\n";
	
}

int main() {
	
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	
	cin >> tc >> T;
	while (T --) process();
	
	return 0;
}