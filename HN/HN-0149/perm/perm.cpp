#include "perm.h"

void init(int c, int t) {
	return;
}

std::vector<int> perm(int n) {
	int N = 3e4 + 7;
	int a[N], b[N], ans[N];
	for(int i = 1; i <= n; i++) a[i] = -1;
	for(int i = 1; i <= n; i++) b[i] = -1;
	int flag = n;
	for(int i = 2; i <= n; i++){
		if(flag == n){
			a[i] = query(i - 1, n - 1);
			if(!a[i]) flag = i - 1;
		}
		if(flag < n){
			if(i == n) continue;
			b[i] = query(0, i - 1);
		}
	}
	if(flag < n) b[flag] = query(0, flag - 1);
	a[1] = b[n] = n;
	ans[flag] = 0;
	int l = flag, r = flag, zrr = 0;
	std::vector<int> cutezrr;
	while(zrr < n - 1){
		int fl, fr;
		if(a[l] > zrr + 1) fl = 2;
		else fl = 1;
		if(b[r] > zrr + 1) fr = 1;
		else fr = 2;
		if(fl == 2 && fr == 1){
			ans[cutezrr.back()] = ++zrr;
			cutezrr.pop_back();
			continue;
		}
		if(fl == 1){
			int ll = 1, rr = l - 1, aans = -1;
			while(ll <= rr){
				int mid = (ll + rr) >> 1;
				if(a[mid] > zrr + 1) aans = mid, ll = mid + 1;
				else rr = mid - 1;
			}
			ans[aans] = ++zrr;
			for(int i = aans + 1; i < l; i++) cutezrr.push_back(i);
			l = aans;
		}else{
			int ll = r + 1, rr = n, aans = -1;
			while(ll <= rr){
				int mid = (ll + rr) >> 1;
				if(b[mid] > zrr + 1) aans = mid, rr = mid - 1;
				else ll = mid + 1;
			}
			ans[aans] = ++zrr;
			for(int i = r + 1; i < aans; i++) cutezrr.push_back(i);
			r = aans;
		}
	}
	std::vector<int> hke;
	for(int i = 1; i <= n; i++) hke.push_back(ans[i]);
	return hke;
}
