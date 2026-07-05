#include "perm.h"
//#include <bits/stdc++.h>
int c, T;
void init(int C, int t) {
	c = C;
	T = t;
	return ;
}
std::vector<int> perm(int n) {
	std::vector<int> res(n);
	int l = query(0, n - 2), mid = 0;
	int tmp;
	int cnt[30010], pos[30010];
	for(int i = 0; i < n; i++) cnt[i] = pos[i] = 0;
	res[n - 1] = l;
	++cnt[l];
	pos[l] = n - 1;
	for(int i = n - 2; i > 0; i--) {
		if(l == 0) {
			mid = i + 1;
			break;
		}
		tmp = query(0, i - 1);
		if(tmp < l) {
			res[i] = l = tmp;
			pos[l] = i;
			if(tmp == 0) {
				mid = i;
				break;
			}
		}
		++cnt[l];
	}
	if(mid > 0) {
		l = query(1, n - 1);
		res[0] = l;
		++cnt[l];
		pos[l] = 0;
	}
	for(int i = 1; i < mid; i++) {
		tmp = query(i + 1, n - 1);
		if(tmp < l) {
			res[i] = l = tmp;
			pos[l] = i;
		}
		++cnt[l];
	}
//	for(int i = 0; i < n; i++) {
//		std::cout << i << ' ' << cnt[i] << ' ' << pos[i] << std::endl;
//	}
//	std::cout << mid << std::endl;
	int _ = n - 1;
	for(int i = n - 1; i > 0; --i) {
		if(cnt[i]) continue;
		while(cnt[_] <= 1) --_;
		--cnt[_];
		if(pos[_] < mid) ++pos[_];
		else --pos[_];
		res[pos[_]] = i;
	}
//	for(int i = 0; i < n; i++) {
//		std::cout << res[i] << ' ';
//	}
//	std::cout << std::endl;
	return res;
}
/*
0 1
10
9 8 2 6 0 1 3 7 5 4

*/
