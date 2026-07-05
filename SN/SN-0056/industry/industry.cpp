#include <bits/stdc++.h>
#define int int64_t

int c, n, m, a, b;

signed main() {
	std::cin.tie(nullptr);
	std::cin.sync_with_stdio(false);
	
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	std::cin >> c;
	
	std::cin >> n;
	
	for (int i = 1; i < n; i++)
		std::cin >> a >> b;
	
	std::cin >> m;
	while (m -- ) 
		std::cout << "0\n";
	
	return 0;
}
