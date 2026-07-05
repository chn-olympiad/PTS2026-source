// SN-0056 

#include <bits/stdc++.h>
#define int int64_t

int c, t, n, k;
std::string s;

bool check(const std::string& t) {
	if (t.find(s) == t.npos) 
		return false;
	
	int sum = 0;
	for (int l = 0; l < t.size(); l++)
		for (int len = 1; l + len - 1 < t.size(); len++)
			if (t.substr(l, len) < s)
				sum += 1;
	
	if (sum != k) return false;
	return true;
}

signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	std::cin.tie(nullptr);
	std::cin.sync_with_stdio(false);
	
	std::cin >> c >> t;
	
	while (t -- ) {
		std::cin >> n >> k >> s;
		
		if (c <= 3) {
			std::string ans = "Impossible";
			for (int i = 1; i <= 15 && ans == "Impossible"; i++) 
				for (int j = 0; j < 1 << i; j++) {
					std::string t;
					for (int k = 0; k < i; k++)
						t += (j >> k & 1) + '0';
					if (check(t)) {
						ans = t;
						break;
					}
				}
			
			std::cout << ans << "\n";
		}
	}
	
	return 0;
}
