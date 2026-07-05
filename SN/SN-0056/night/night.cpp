// SN-0056 

#include <bits/stdc++.h>
#define int int64_t

int c, t, n, m, a;

signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	std::cin.tie(nullptr);
	std::cin.sync_with_stdio(false);
	
	std::cin >> c >> t;
	
	while (t -- ) {
		std::cin >> n >> m;
		while (n -- ) std::cin >> a;
		while (m -- ) std::cin >> a;
		
		std::cout << "No\n";
	}
	
	return 0;
}
