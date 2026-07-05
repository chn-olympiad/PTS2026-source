#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}

int id[200010], ans[200010], suf[200010];
int f[200010];

int find(int x) {
	return x == f[x] ? x : f[x] = find(f[x]);
}

std::vector<int> perm(int n) {
	for (int i = 0; i <= n; ++i) id[i] = ans[i] = suf[i] = 0;
	for (int i = 1; i <= n; ++i) f[i] = i;
	int val = n, ld = -1;
	
	std::vector<int> res(n);
	for (int i = n - 1; i >= 1; --i) {
		int v = query(0, i - 1);
		ans[i] = v;
		
		if (v != val) {
			id[v] = i + 1;
		}
		
//		cout << v << ' ' << val << endl;
		
		if (val && !v) {
			ld = i + 1;
			break;
		}
		val = v;
	}

	if (ld == -1) {
		if (ld == -1) ld = 1;
	
		int l = ld, r = ld, nwv = 1;
		res[ld - 1] = 0;
		f[ld] = ld + 1;
		ans[n] = n;
	
		for (int i = 1; i < n; ++i) {
			if (id[i] == -1) continue;
	
			if (ans[r] > i) {
				int nev = 0;
				while (l > 1) {
					--l;
					
					nev = query(l - 1, r - 1);
					if (nev > i) {
						break;
					}
				}
				
				res[l - 1] = i;
				f[find(l)] = find(l) + 1;
				
				for (int j = nwv; j < nev; ++j) {
					if (j == i) continue;
	
					id[j] = -1;
					
					res[find(l) - 1] = j;
					f[find(l)] = find(l) + 1;
				}
				nwv = nev;
			} else {
				int L = r + 1, R = n;
				while (L < R) {
					int mid = (L + R) >> 1;
					
					if (ans[mid] > i) R = mid;
					else L = mid + 1;
				}
	
				int nev = (l == 1 ? ans[L] : query(l - 1, L - 1));
				r = L;
				res[r - 1] = i;
				f[find(r)] = find(r) + 1;
				for (int j = nwv; j < nev; ++j) {
					if (j == i) continue;
					
					id[j] = -1;
					res[find(l) - 1] = j;
					f[find(l)] = find(l) + 1;
				}
				nwv = nev;
			}
		}
	
	    return res;
	} else {
		for (int i = 0; i < ld; ++i) {
			suf[i + 1] = query(i, n - 1);
		}
		
		int l = ld, r = ld;
		res[ld - 1] = 0;
		f[ld] = ld + 1;
		ans[n] = n;
		suf[1] = n;

		for (int i = 1; i < n; ++i) {
//			cout << l << ' ' << r << endl;
			if (ans[r] > i) {
				int L = 1, R = l;
				
				while (L < R) {
					int mid = (L + R + 1) >> 1;

					if (suf[mid] > i) L = mid;
					else R = mid - 1;
				}
				
				res[find(L) - 1] = i;
				f[find(L)] = find(L) + 1;
				l = L;
			} else {
				int L = r, R = n;
				while (L < R) {
					int mid = (L + R) >> 1;
					
					if (ans[mid] > i) R = mid;
					else L = mid + 1;
				}
//				cout << R << ' ' << ans[L] << endl;
				
				if (r != R) {
					res[R - 1] = i;
					f[find(R)] = find(R) + 1;
				} else {
					res[find(l) - 1] = i;
					f[find(l)] = find(l) + 1;
				}
				r = R;
			}
		}
		
//		for (auto v : res) cout << v << ' ';
//		cout << endl;
		
		return res;
	}
}
