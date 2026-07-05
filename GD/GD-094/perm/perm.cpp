#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c, int t) {
	
}

struct Node { int l, r, mn; };

std::vector<int> perm(int n) {
	vector<int> ans(n), used(n);
	vector<Node> p;
	for (int i = 0; i < n; i++) ans[i] = -1;
	int lst = -1, pos = -1;
	for (int j = 0; j < n; j++) {
		int q = j < n - 1 ? query(j + 1, n - 1) : 0;
		if (q == lst) continue;
		ans[j] = q, used[q] = 1;
		if (pos != -1 && pos + 1 <= j - 1) {
			p.push_back({ pos + 1, j - 1, lst });
		}
		lst = q, pos = j;
		if (q == 0) break;
	}
	lst = -1, pos = -1;
	for (int j = n - 1; j >= 0; j--) {
		int q = j > 0 ? query(0, j - 1) : 0;
		if (q == lst) continue;
		ans[j] = q, used[q] = 1;
		if (pos != -1 && j + 1 <= pos - 1) {
			p.push_back({ j + 1, pos - 1, lst });
		}
		lst = q, pos = j;
		if (q == 0) break;
	}
	
	sort(p.begin(), p.end(), [](Node x, Node y) { return x.mn < y.mn; });
	
	int x = 0;
	for (Node m : p) {
		for (int i = m.l; i <= m.r; i++) {
			while (used[x]) x++;
			ans[i] = x, used[x] = 1;
		}
	}
	
	return ans;
}
