#include "perm.h"
#include <bits/stdc++.h>

constexpr int maxn = 30010;
struct bingchaji {
	int fa[maxn];
	int find(int x) {
		if (fa[x] != x) fa[x] = find(fa[x]);
		return fa[x];
	}
	void merge(int x, int y) {
		x = find(x), y = find(y);
		if (x == y) return ;
		fa[x] = y;
		return ;
	}
	void ins(int x) {
		if (x > 0) merge(x - 1, x);
		return ;
	}
} bcz;

int C;
void init(int c, int t) {
	C = c;
	return ;
}

int get0(int l, int r) {
	if (l == r) return l;
	int mid = ((l + r) >> 1);
	int res = query(l, mid);
	if (res != 0) return get0(l, mid);
	else return get0(mid + 1, r);
}
std::vector <int> perm(int n) {
	for (int i = 0; i < n; i++) {
		bcz.fa[i] = i;
	}
	std::vector <int> pos(n, -1);
	if (C == 9 || C == 10) pos[0] = 0;
	else pos[0] = get0(0, n - 1);
	bcz.ins(pos[0]);
	int minidx = pos[0], maxidx = pos[0], mx = 1, x = 1;
	while (x < n) {
//		std::cout << minidx << ' ' << maxidx << '\n';
		if (mx > x) {
			pos[x] = bcz.find(minidx) + 1;
			bcz.ins(pos[x]);
//			std::cout << x << ' ' << pos[x] << '\n';
			x++;
			continue;
		}
		int rans, nowans;
		if (!minidx) rans = x + 1;
		else if (maxidx == n + 1) rans = x;
		else rans = query(minidx, n - 1);
		if (rans > x) {
			while (1) {
				maxidx++;
				nowans = query(minidx, maxidx);
				mx = nowans;
				if (nowans > x) break;
			}
			pos[x] = maxidx;
//			std::cout << x << ' ' << pos[x] << '\n';
			bcz.ins(pos[x]);
			x++;
			continue;
		} else {
			while (1) {
				minidx--;
				nowans = query(minidx, maxidx);
				mx = nowans;
				if (nowans > x) break;
			}
			pos[x] = minidx;
//			std::cout << x << ' ' << pos[x] << '\n';
			bcz.ins(pos[x]);
			x++;
			continue;
		}
	}
	std::vector <int> ans(n, -1);
	for (int i = 0; i < n; i++) {
		ans[pos[i]] = i;
	}
	return ans;
}
