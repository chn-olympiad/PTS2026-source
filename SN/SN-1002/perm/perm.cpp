#include "perm.h"
#include <bits/stdc++.h>

int C, N;
void init(int c, int t) {
	C = c;
    return;
}
int gtp2(int x) {
	int p = 0;
	while (x) {
		p++;
		x >>= 1;
	}
	return p;
}
std::map<std::pair<int, int>, int> zd;
int qur(int l, int r) {
	if (l == 0 && r == N - 1) {
		return N;
	}
	if (zd.count({l, r}) == 0) {
		int ret = query(l, r);
		zd[{l, r}] = ret;
		return ret;
	} 
	return zd[{l, r}];
}
std::vector<int> perm(int n) {
	N = n;
	zd.clear();
    std::vector<int> ans(n,-1);
	int p0 = 0;
	for (int i = n - 1; i > 0; i--) {
		int ret = qur(0, i);
		if (ret == 0) {
			p0 = i + 1;
			break;
		}
	}
	ans[p0] = 0;
	int l, r;
	l = r = p0;
	std::set<int> ct;
	std::vector<int> bucl(n + 1, -1), bucr(n + 1, -1), pl(n + 1), pr(n + 1);
	if (0 && C >= 11 && C <=12) {
		int mx = 1;
		while (1) {
			if (l > 0) {
				int ret = qur(l - 1, r);
				if (ret > mx) {
					l--;
					ans[l] = mx;
					mx++;
				}
				else {
					r++;
					ans[r] = mx;
					mx++;
				}
			} else {
				if (r == n) {
					break;
				}
				r++;
				ans[r] = mx;
				mx++;
			}
		}
	} else {
		pl[p0] = qur(0, p0);
		for (int i = p0 + 1; i < n; i++) {
			pl[i] = qur(0, i);
			for (int j = pl[i - 1]; j < pl[i]; j++) {
				bucl[j] = i;
			}
		}
		pr[p0] = qur(p0, n - 1);
		for (int i = p0 - 1; i >= 0; i--) {
			pr[i] = qur(i, n - 1);
			for (int j = pr[i + 1]; j < pr[i]; j++) {
				bucr[j] = i;
			}
		}
		for (int i = 1; i < n; i++) {
			int ft = -1;//1 for left,2 for right,-1 for mid
			if (bucl[i] != -1) {
				if (bucr[i] != -1) {
					int mtl = pl[bucl[i]] - pl[bucl[i] - 1];
					int mtr = pr[bucr[i]] - pr[bucr[i] + 1];
					if (mtl > mtr) {
						ft = 1;
					}
					else {
						ft = 2;
					}
					if (ans[bucl[i]] != -1) {
						ft = 1;
					}
					if (ans[bucr[i]] != -1) {
						ft = 2;
					}
					if (ans[bucl[i]] != -1 && ans[bucr[i]] != -1) {
						ft = -1;
					}
				} else {
					if (ans[bucl[i]] != -1) {
						ft = -1;
					} else ft = 2;
				}
			} else {
				if (ans[bucr[i]] != -1) {
					ft = -1;
				} else ft = 1; 
			}
			//std::cerr<<i<<"\n";
			if (ft == 2) {
				ans[bucl[i]] = i;
				for (int k = r + 1; k < bucl[i]; k++) {
					ct.insert(k);
				}
				r = bucl[i];
			} else if (ft == 1) {
				ans[bucr[i]] = i;
				for (int k = bucr[i] + 1; k < l; k++) {
					ct.insert(k);
				}
				l = bucr[i];
			} else {
				ans[*ct.begin()] = i;
				//std::cerr<<' '<<(*ct.begin())<<"\n";
				ct.erase(ct.begin());
			}
		}
	}
	//for (auto tmp : ans) {
	//	std::cerr << tmp << ' ';
	//}
	return ans;
}
