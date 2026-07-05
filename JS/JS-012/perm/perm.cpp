// Vanity Overriding Wisdom.

#include "perm.h"
#include <bits/stdc++.h>
using std::cin; using std::cout;
using std::cerr; using std::endl;
using std::min; using std::max;
using std::vector; using std::sort;

using u32 = uint32_t;
using u64 = uint64_t;

void init(int c, int t) {}
int query(int l, int r);

vector<int> perm(int n) {
	vector<int> res(n, -1), use(n, 0), posstk(n + 1, 0);
	int r = n - 2, x = n;
	while (r >= 0) {
		int y = query(0, r);
		if (x != y) {
			use[y] = 1, res[r + 1] = y, x = y;
			if (x == 0) {
				int qx = query(r + 1, n - 1);
				for (int i = r; i >= 0; --i) {
					int qy = (i == 0 ? n : query(i, n - 1));
					if (qx != qy) use[qx] = 1, res[i] = qx, qx = qy;
				}
				break;
			}
		}
		if (r == 0) use[0] = 1, res[0] = 0;
		--r;
	}
	// for (int i = 0; i < n; ++i) cerr << res[i] << " \n"[i == n - 1];
	int posl = 0, posr = 0, top = 0;
	while (res[posl] != 0) ++posl, ++posr;
	for (int i = 0; i < n; ++i) if (use[i] == 0) {
		res[posstk[top--]] = i;
	} else {
		int dpos = 0;
		while (res[dpos] != i) ++dpos;
		if (dpos < posl) {
			while (posl > dpos) if (res[--posl] == -1) posstk[++top] = posl;
		} else {
			while (posr < dpos) if (res[++posr] == -1) posstk[++top] = posr;
		}
	}
	// for (int i = 0; i < n; ++i) cerr << res[i] << " \n"[i == n - 1];
	return res;
}
