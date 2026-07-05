#include<bits/stdc++.h>
#include "perm.h"
#define N 30005
#define debug() cout << "QwQ\n"
using namespace std;
int a[N];
void init(int c, int t) {
	return;
}
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static 
vector<int> perm(int n) {
	memset(a, -1, sizeof a);
	int l = 0, r = n - 1, L, R, mid;
	while (l < r) {
		mid = l + r >> 1;
		if (query(l, mid)) r = mid;
		else l = mid + 1;
	}
	L = R = l;
	a[l] = 0;
//	cout << "0 : " << l << "\n";
	for (int i = 1; i < n; i++) {
		if (R - L != i - 1) {
			int x = query(L, R);
			if (x > i) {
				for (int j = L, k = i; j <= R && k < x; j++) {
					if (a[j] != -1) continue;
					a[j] = k;
					k++;
				}
			}
			i = x;
			if (i >= n) break;
		}
		l = 0, r = L - 1;
		bool flag = 1;
		if (query(0, R) == i) l = R + 1, r = n - 1, flag = 0;
//		cout << l << " " << r << "\n";
		while (l < r) {
			if (flag) {
				mid = l + r + 1 >> 1;
				if (query(mid, R) == i) r = mid - 1;
				else l = mid;
			}
			else {
				mid = l + r >> 1;
				if (query(L, mid) == i) l = mid + 1;
				else r = mid;
			}
		}
		L = min(L, l);
		R = max(R, l);
		a[l] = i;
//		cout << i << " : " << l << "\n";
	}
	vector<int> ans;
	for (int i = 0; i < n; i++) ans.push_back(a[i]);
	return ans;
}


/*
T1 : 45 ~ 55
第一次写交互，希望不会有问题QwQ
*/