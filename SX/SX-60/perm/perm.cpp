#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
#define fi first
#define se second

void init(int c, int t) {
    return;
}
struct nd{
	int fi, se, val;
};
bool cmp(nd a, nd b){
	return a.se < b.se;
}

vector<int> perm(int n) {
	vector<int> ans(n, 0);
	nd pos[n + 10];
	bool visn[n + 10], visp[n + 10];
	for(int i = 0;i < n;i++){
		pos[i].se = 0x7f7f7f7f;
		pos[i].fi = 0;
		visn[i] = 0;
		visp[i] = 0;
	}
    for(int i = 0;i < n;i++){
		int v = query(i, i);
		if(v == 1){
			pos[0] = {i, i, 0};
			break;
		}
	}
	int l = pos[0].fi, r = pos[0].fi, k = 1;
	while(k < n){
		for(int ll = l;ll >= 0;ll--){
			int v = query(ll, r);
			if(v > k){
				if(v - k > 1){
					for(int i = k + 1;i < v;i++){
						pos[i] = {ll + 1, r - 1, i};
					}
				}
				l = ll;
				pos[k] = {l, l, k};
				k = v;
				break;
			}
		}
		for(int rr = r;rr < n;rr++){
			int v = query(l, rr);
			if(v > k){
				if(v - k > 1){
					for(int i = k + 1;i < v;i++){
						pos[i] = {l + 1, rr - 1, i};
					}
				}
				r = rr;
				pos[k] = {r, r, k};
				k = v;
				break;
			}
		}
	}
	sort(pos, pos + n, cmp);
	for(int i = 0;i < n;i++){
		if(pos[i].fi == pos[i].se){
			visp[pos[i].fi] = 1;
 			ans[pos[i].fi] = pos[i].val;
		}else{
			int j = pos[i].fi;
			while(visp[j]) j++;
			visp[j] = 1;
 			ans[j] = pos[i].val;
		}
	}
	return ans;
}
