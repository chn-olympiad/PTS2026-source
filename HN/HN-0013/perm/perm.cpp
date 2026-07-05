#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
map<pair<int, int>, int> mp;
void init(int c, int t) {
	return;
}
int q(int l, int r) {
	if(l > r)
		return 0;
	if(mp.count({l, r}))
		return mp[{l, r}];
	return mp[{l, r}] = query(l, r);
}
vector<int> perm(int n) {
	int p = n - 1;
	vector<int> a(n, -1), b(n, 0);
	mp.clear();
	for(int i = 0, j = n - 1, cur = n; i <= j;) {
		while(b[p])
			p--;
		if(i == j) {
			a[i] = p;
			break;
		}
		int x = a[i], y = a[j];
		if(!~x)
			x = q(i + 1, j);
		if(!~y)
			y = q(i, j - 1);
		if(x == cur && y == cur) {
			a[i++] = p--;
			while(b[p])
				p--;
			a[j--] = p--;
			while(b[p])
				p--;
			continue;
		}
		if(x == cur) {
			a[i++] = p--;
			while(b[p])
				p--;
			continue;
		}
		if(y == cur) {
			a[j--] = p--;
			while(b[p])
				p--;
			continue;
		}
		a[i] = x, a[j] = y;
		if(x < y) {
			b[a[j--] = y] = 1, cur = y;
			continue;
		}
		b[a[i++] = x] = 1, cur = x;
	}
	for(int i : a)
		cout << i << ' ';
	cout << '\n';
	return a;
}