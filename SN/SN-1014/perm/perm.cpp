//SN-1014
#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c, int t) {
	
}

int n;
map<pair<int, int>, int> mp;

int _query(int l, int r) {
	pair<int, int> t;
	t.first = l, t.second = r;
	if(mp[t] != 0) 
		return mp[t];
	return query(l, r);
}

int find_l(int x, int L, int R) {
	int l = 0, r = L - 1, res = -1;
	while(l <= r) {
		int mid = (l + r) >> 1;
		if(_query(mid, R) >= x + 2) {
			l = mid + 1;
			res = mid;
		}
		else
			r = mid - 1;
	}
	return res;
}

int find_r(int x, int L, int R) {
	int l = R + 1, r = n - 1, res = -1;
	while(l <= r) {
		int mid = (l + r) >> 1;
		if(_query(L, mid) >= x + 2) {
			r = mid - 1;
			res = mid;
		}
		else
			l = mid + 1;
	}
	return res;
}

vector<int> perm(int _) { n = _; mp.clear();//×æ×Ú 
	vector<int> ans(n);
	for(int i = 0; i < n; i++) ans[i] = -1;
	int tot = 0;
	int L = n, R = -1;
	int l = 0, r = n - 1, res = -1;
	while(l < r) {
		int mid = (l + r) >> 1;
		if(_query(l, mid) >= 1) {
			r = mid;
			res = mid;
		}
		else {
			l = mid + 1;
		}
	}
	ans[res] = 0;
	L = res, R = res;
	while(L != 0 || R != n - 1) {
		int res = find_l(tot, L, R);
		if(res != -1) {
			L = res;
			int k = _query(L, R);
			for(int i = L; tot < k - 1 && i < R; i++) if(ans[i] == -1) ans[i] = ++tot;
			continue;	
		}
		res = find_r(tot, L, R);
		if(res != -1) {
			R = res;
			int k = _query(L, R);
			for(int i = R; tot < k - 1 && i > L; i--) if(ans[i] == -1) ans[i] = ++tot;
		}
		// cout << tot << " " << L << " " << R << " " << endl;
	}
	for(int i = 0; i < n; i++) {
		// if(ans[i] == -1) ans[i] = ++tot;
		// cout << ans[i] << " " ;
	}
	return ans;
}
