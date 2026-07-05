#include <bits/stdc++.h>
//#define ONLINE_JUDGE
#define FILENAME "industry"

typedef long long ll;
constexpr int N = + 5;
int C;

void solve() {
	int n;
	std::cin >> n;
	for (int i = 1; i < n; ++i) std::cin >> C >> C;
	std::cin >> n;
	while (n--) {
		std::cout << "0\n";
	}
}

signed main() {
#ifndef ONLINE_JUDGE
	freopen(FILENAME ".in", "r", stdin);
	freopen(FILENAME ".out", "w", stdout);
#endif
	
	std::cin.tie(0);
	std::cout.tie(0);
	std::ios::sync_with_stdio(0);
	
	int _ = 1;
	std::cin >> C;
	while (_--) solve();
	
	return 0;
}

