#include <bits/stdc++.h>

const int N = 100;

int n, m, a[N], b[N], q[N], ql, qr, st[N], tp;

bool dfs(int i) {
	if (i == m) {
		for (int j = ql, k = 1; k <= m; ++j, ++k)
			if (q[j] != b[k])
				return false;
		return true;
	}
	int a, b;
	a = q[qr], b = q[qr - 1];
	q[--ql] = q[qr] ^ q[qr - 1], qr -= 2;
	if (dfs(i - 1)) {
		st[++tp] = 2;
		return true;
	}
	++ql, qr += 2, q[qr] = a, q[qr - 1] = b;
	a = q[ql], b = q[ql + 1];
	q[++qr] = q[ql] ^ q[ql + 1], ql += 2;
	if (dfs(i - 1)) {
		st[++tp] = 1;
		return true;
	}
	--qr, ql -= 2;
	q[ql] = a, q[ql + 1] = b;
	return false;
}

void solve() {
	std::cin >> n >> m;
	for (int i = 1; i <= n; ++i)
		std::cin >> a[i];
	for (int i = 1; i <= m; ++i)
		std::cin >> b[i];
	ql = n * 2, qr = ql - 1;
	for (int i = 1; i <= n; ++i)
		q[++qr]  = a[i];
	if (dfs(n)) {
		std::cout << "Yes\n";
		while (tp)
			std::cout << st[tp--] << " ";
		std::cout << "\n";
	} else
		std::cout << "No\n";
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	std::ios::sync_with_stdio(false), std::cin.tie(nullptr);
	int _, t;
	std::cin >> _ >> t;
	while (t--)
		solve();
}
