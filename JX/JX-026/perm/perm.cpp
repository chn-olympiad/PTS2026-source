#include "perm.h"

void init(int c, int t){
	return ;
}
std::vector <int> perm(int n){
	int stk[30005], tot = 0;
	int pl[30005], lp[30005];
	std::vector <int> q;
	int l = 0, r = n - 1, zero = 0;
	while(l <= r){
		int mid = (l + r) >> 1;
		lp[mid] = query(0, mid);
		if(lp[mid] > 0) zero = mid, r = mid - 1;
		else l = mid + 1;
	}
	l = r = zero; pl[zero] = 0;
	int v = 0, L = query(0, zero) - 1;
	for(int i = 1; i < n; i++){
		if(v >= i) pl[stk[tot--]] = i;
		else{
			if(L >= i){
				while(v < i) l--, v = query(l, r) - 1, stk[++tot] = l;
				tot--;
				pl[l] = i;
			}else{
				while(v < i) r++, v = query(l, r) - 1, stk[++tot] = r;
				tot--;
				pl[r] = i;
				if(lp[r]) L = lp[r] - 1;
				else if(l == 0) L = v;
				else L = query(0, r) - 1;
			}
		}
	}
	for(int i = 0; i < n; i++) q.emplace_back(pl[i]);
	return q;
}
