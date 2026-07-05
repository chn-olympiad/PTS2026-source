#include <bits/stdc++.h>

struct Chothlly {
	std::set<std::pair<int, int>> st;
	auto split(int x) {
		auto it = st.lower_bound(std::makepair(x, 0));
		if (it->first == x)
			return it;
		--it;
		st.insert(std::makepair(*it.first, x - 1);
	    st.earse(it);
		return st.insert(std::makepair(x, it.second));
	}
};

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	return 0;
} 
