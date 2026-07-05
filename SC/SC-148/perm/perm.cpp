#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 3e4 + 10;

void init(int c, int t) {
	return;
}


int vis[N];
int get0(int n) {
	int l = 0, r = n - 1, res = 0;
	while(l <= r) {
		int mid = (l + r) / 2;
		if(query(0, mid) != 0) res = mid, r = mid - 1;
		else l = mid + 1;
	}
	return res;
}
std::vector<int> perm(int n) {
	std::vector<int> ans(n, 0);
	for(int i = 0; i < n; i++) vis[i] = 0;
	vis[0] = 1;
	int L = get0(n);
	int p0 = L;
	int R = L, mex = 1;// 找 mex
	// cout << p0 << "\n";
	while(L > 0 || R < n - 1) {
		int ql = query(0, R);
		if(ql > mex) {
			int l = 0, r = L - 1, pos = 0;
			while(l <= r) {
				int mid = (l + r) / 2;
				if(query(mid, R) > mex) {
					l = mid + 1, pos = mid;
				}
				else r = mid - 1;
			}
			int nw = query(pos, R);
			for(int i = pos; i <= R; i++) {
				if(ans[i] || i == p0) continue;
				ans[i] = mex++;
				vis[ans[i]] = 1;
				if(mex == nw) break;
			}
			mex = nw;
			L = pos;
		}// 在左
		else {
			int l = R + 1, r = n - 1, pos = n - 1;
			while(l <= r) {
				int mid = (l + r) / 2;
				if(query(L, mid) > mex) r = mid - 1, pos = mid;
				else l = mid + 1;
			}
			int nw = query(L, pos);
		
			for(int i = pos; i >= L; i--) {
				if(ans[i] || i == p0) continue;
				ans[i] = mex++;
				vis[ans[i]] = 1;
				if(mex == nw) break;
			}
			mex = nw;
			R = pos;
		}
	}
	for(int i = 0, j = 0; i < n; i++) {
		if(i == p0) continue;
		if(ans[i]) continue;
		while(vis[j]) j++;
		ans[i] = j;
		j++;
	}
	return ans;
}
//g++ grader.cpp std.cpp -o a -std=gnu++14 -O2 -static
/*
0 1
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50

*/