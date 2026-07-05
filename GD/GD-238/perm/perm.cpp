#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

const int MXN = 3e4;
const int INF = 0x3f3f3f3f;

std::vector< int > res;
int C, k, cnt, l, r, preval;
set< int > s;

void init(int c, int t){
	C = c;
    return;
}

int fnd(int l, int r){
	if(l == r) return l;
	int md = l + r >> 1;
	return query(l, md) ? fnd(l, md) : fnd(md + 1, r);
}

std::vector< int > perm(int n){
	int i;
	res.resize(n);
	for(i = 0;i < n;++i) res[i] = 0;
	s.clear();
	for(i = 0;i < n;++i) s.insert(i);
	if(9 <= C && C <= 10){
		l = r = k = 0;
		cnt = 0;
		preval = 1;
		s.erase(k);
		for(;r + 1 < n;){
			for(;;){
				int tmp = query(l, ++r);
				if(tmp > preval){
					preval = tmp;
					break;
				}
			}
			for(;cnt + 1 < preval;){
				auto it = s.upper_bound(r);
				i = *(--it);
				res[i] = ++cnt;
				s.erase(it);
			}
		}
		return res;
	}
	if(11 <= C && C <= 12){
		l = r = k = fnd(0, n - 1);
		cnt = 0;
		for(;l || r + 1 < n;){
			int tmp = r + 1 < n ? query(l, r + 1) : 0;
			if(tmp == cnt + 2) res[++r] = ++cnt;
			else res[--l] = ++cnt;
		}
		return res;
	}
	l = r = k = fnd(0, n - 1);
	cnt = 0;
	preval = 1;
	s.erase(k);
	for(;l || r + 1 < n;)
		if(query(l, n - 1) > preval){
			for(;;r += 5){
				int tmp = r + 5 < n ? query(l, r + 5) : INF;
				if(tmp > preval){
					for(i = 1;i < 5;++i){
						int tmpp = query(l, r + i);
						if(tmpp > preval){
							r += i;
							preval = tmpp;
							break;
						}
					}
					if(i == 5){
						r += 5;
						preval = tmp;
					}
					break;
				}
			}
			for(;cnt + 1 < preval;){
				auto it = s.upper_bound(r);
				i = *(--it);
				res[i] = ++cnt;
				s.erase(it);
			}
		}
		else{
			for(;;l -= 5){
				int tmp = l - 5 >= 0 ? query(l - 5, r) : INF;
				if(tmp > preval){
					for(i = 1;i < 5;++i){
						int tmpp = query(l - i, r);
						if(tmpp > preval){
							l -= i;
							preval = tmpp;
							break;
						}
					}
					if(i == 5){
						l -= 5;
						preval = tmp;
					}
					break;
				}
			}
			for(;cnt + 1 < preval;){
				auto it = s.lower_bound(l);
				i = *it;
				res[i] = ++cnt;
				s.erase(it);
			}
		}
	return res;
}
