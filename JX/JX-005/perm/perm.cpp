#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c, int t) {
	return;
}
map<pair<int, int>, int>mp;
int qq(int l, int r) {
	if(mp.count({l, r})) return mp[{l, r}];
	else return mp[{l, r}] = query(l, r);
}
std::vector<int> perm(int n) { mp.clear();
	// ----------------------------------------------------------------- log n
	// int l = 0, r = n - 1, pos0;
	// while(l < r) {
	// 	int mid = l + r >> 1;
	// 	if(qq(l, mid) == 0) l = mid + 1;
	// 	else r = mid;
	// }
	// -----------------------------------------------------------------3n/2
	// l = pos0, r = pos0; set<int> ss; bool flag = (l < (n - 1) - r);
	// for(int now = 1, nxt; now < n; now = nxt) {
	// 	if(l == 0 && r == n - 1) break;
	// 	if(l == 0) {
	// 		while(r < n - 1) {
	// 			int q = qq(l, ++r); ss.insert(r);
	// 			if(q > now) { nxt = q; break; }
	// 		} a[r] = now; ss.erase(r);
	// 	} else if(r == n - 1) {
	// 		while(l > 0) {
	// 			int q = qq(--l, r); ss.insert(l);
	// 			if(q > now) { nxt = q; break; }
	// 		} a[l] = now; ss.erase(l);
	// 	} else {
	// 		int p = (flag ? qq(l, n - 1) : qq(0, r));
	// 		if(flag) {
	// 			if(p == now) {
	// 				while(l > 0) {
	// 					int q = qq(--l, r); ss.insert(l);
	// 					if(q > now) { nxt = q; break; }
	// 				} a[l] = now; ss.erase(l);
	// 			} else {
	// 				while(r < n - 1) {
	// 					int q = qq(l, ++r); ss.insert(r);
	// 					if(q > now) { nxt = q; break; }
	// 				} a[r] = now; ss.erase(r);
	// 			}
	// 		} else {
	// 			if(p > now) {
	// 				while(l > 0) {
	// 					int q = qq(--l, r); ss.insert(l);
	// 					if(q > now) { nxt = q; break; }
	// 				} a[l] = now; ss.erase(l);
	// 			} else {
	// 				while(r < n - 1) {
	// 					int q = qq(l, ++r); ss.insert(r);
	// 					if(q > now) { nxt = q; break; }
	// 				} a[r] = now; ss.erase(r);
	// 			}
	// 		}
	// 	} for(int i = now + 1; i < nxt; i++) a[*ss.begin()] = i, ss.erase(ss.begin());
	// }
	// --------------------------------------------------------------------------------  n
	mp[{0, n - 1}] = n;
	int l = 0, r = n - 1, pos0;
	while(r > 0) {
		if(qq(l, --r) == 0) {pos0 = r + 1; break;}
	}
	vector<int> a(n);
	int pl = qq(0, pos0); r = pos0;
	for(int now = pl, nxt; now < n; now = nxt) {
		while(r < n - 1) {
			int q = qq(0, ++r);
			if(q > now) { nxt = q; a[r] = now; break; }
		}
	}
	int pr = qq(pos0, n - 1); l = pos0;
	for(int now = pr, nxt; now < n; now = nxt) {
		while(l > 0) {
			int q = qq(--l, n - 1);
			if(q > now) { nxt = q; a[l] = now; break; }
		}
	} 
	set<pair<int, int> > ss;
	queue<int> blank;
	for(int i = 0; i < n; i++)
		if(a[i]) ss.insert({a[i], i});
	int pre = 0, nowl = pos0, nowr = pos0;
	while(ss.size()) {
		int nxt = ss.begin() -> first, pos = ss.begin() -> second; ss.erase(ss.begin());
		if(pos < nowl) {
			for(int i = pos + 1; i < nowl; i++)
				blank.push(i);
			nowl = pos;
		} else if(pos > nowr) {
			for(int i = nowr + 1; i < pos; i++)
				blank.push(i);
			nowr = pos;
		}
		for(int i = pre + 1; i < nxt; i++)
			a[blank.front()] = i, blank.pop();
		pre = nxt;
	}
	for(int i = pre + 1; i < n; i++)
		a[blank.front()] = i, blank.pop();
	return a;
}
