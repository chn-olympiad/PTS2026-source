#include "perm.h"
#include <bits/stdc++.h>
int C, T;
int a[30005], f[30005];
void init(int c, int t) {
	C = c, T = t;
	return ;
} 
std::vector<int> perm(int n) {
//	if (C <= 3) {
	if (n == 1) {
		return std::vector<int>{0};
	}
		for (int i = 0; i <= n-1; i++) a[i] = -1, f[i] = -1;
//		std::cout << k << std::endl;
		a[0] = query(1, n-1), a[n-1] = query(0, n-2);
		f[a[0]] = 0, f[a[n-1]] = n-1;
		if (f[0] == -1) {
			for (int i = 1; i <= n-2; i++) {
				if (query(i, i) != 0) {
					a[i] = 0, f[0] = i;
					break;
				}
			}
		}
		int l = f[0], r = f[0];
		for (int i = 1; i <= n-1; i++) {
			int cnt = 0;
			for (int tj = 0; tj <= n-1; tj++) {
				if (f[tj] == -1) cnt++;
			}
			if (!cnt) break;
			if (f[i] != -1) {
				if (f[i] < l) {
					int kk = query(f[i], r);
					int ii = i+1, jj = f[i]+1;
					while (ii < kk) {
						if (f[ii] != -1) ii++;
						else if (a[jj] != -1) jj++;
						else a[jj] = ii, f[ii] = jj, ii++, jj++;
					}
					int iii = n-1;
					for (int jjj = jj; jjj <= l-1; jjj++) {
						while (f[iii] != -1) iii--;
						a[jjj] = iii, f[iii] = jjj;
					}
					l = f[i];
				}
				if (f[i] > r) {
					int kk = query(l, f[i]);
					int ii = i+1, jj = r+1;
//					std::cout << ii << " " << jj << " " << kk << std::endl;
//					for (int tj = 0; tj <= n-1; tj++) {
//						if (f[tj] == -1) std::cout << tj << " ";
//					}
//					std::cout << std::endl;
					while (ii < kk) {
						if (f[ii] != -1) ii++;
						else if (a[jj] != -1) jj++;
						else a[jj] = ii, f[ii] = jj, ii++, jj++;
					}
					int iii = n-1;
//					std::cout<< jj << " " << f[i]-1 << std::endl;
//					for (int tj = 0; tj <= n-1; tj++) {
//						if (f[tj] == -1) std::cout << tj << " ";
//					}
//					std::cout << std::endl;
					for (int jjj = jj; jjj <= f[i]-1; jjj++) {
						while (f[iii] != -1) iii--;
//						std::cout << jjj << " " << iii << std::endl;
						a[jjj] = iii, f[iii] = jjj;
					}
					r = f[i]; 
				}
//				std::cout << i << " " << f[i] << std::endl;
				continue;
			}
//			std::cout << i << std::endl;
			int flag = 0;
			for (int j = l-1; j >= 1; j--) {
				int kk = query(j, r);
				if (kk > i) {
//					std::cout << i << " " << j << std::endl;
					a[j] = i, f[i] = j;
					int ii = i+1, jj = j+1;
//					std::cout << ii << " " << jj << " " << kk << std::endl;
					while (ii < kk) {
						if (f[ii] != -1) ii++;
						else if (a[jj] != -1) jj++;
						else a[jj] = ii, f[ii] = jj, ii++, jj++;
					}
					int iii = n-1;
					for (int jjj = jj; jjj <= l-1; jjj++) {
						while (f[iii] != -1) iii--;
						a[jjj] = iii, f[iii] = jjj;
					}
					flag = 1;
					break;
				} 
			}
			if (flag) {
				l = std::min(l, f[i]), r = std::max(r, f[i]);
				continue;
			}
			for (int j = r+1; j <= n-2; j++) {
				int kk = query(l, j);
				if (kk > i) {
					a[j] = i, f[i] = j;
					int ii = i+1, jj = r+1;
					while (ii < kk) {
						if (f[ii] != -1) ii++;
						else if (a[jj] != -1) jj++;
						else a[jj] = ii, f[ii] = jj, ii++, jj++;
					}
					int iii = n-1;
//					std::cout<< f[iii] << std::endl;
					for (int jjj = jj; jjj <= j-1; jjj++) {
						while (f[iii] != -1) iii--;
//						std::cout << jjj << " " << iii << std::endl;
						a[jjj] = iii, f[iii] = jjj;
					}
					break;
				}
			}
			l = std::min(l, f[i]), r = std::max(r, f[i]);
		} 
//		for (int i = 0; i <= n-1; i++) std::cout << a[i] << " ";
//		std::cout << std::endl;
		std::vector <int> v;
		for (int i = 0; i <= n-1; i++) v.push_back(a[i]);
		return v;
//	}
}
