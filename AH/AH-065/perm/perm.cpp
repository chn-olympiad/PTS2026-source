#include <iostream>
#include <cstring>
#include "perm.h"

//int c, t;
namespace uerror{
	std::vector<int> a[30005];
	//int a[30005][30005];
	std::vector<int> ans(30005, -1);
	std::vector<int> ret;
	std::vector<bool> used(30005, false);
	//int ans[30005];

	int c, t;
	void init(int a, int b) {
		c = a, t = b;
		return;
	}

	std::vector<int> perm(int n) {
		if (c>=1&&c<=8) {
			for (int i=0; i<n; ++i) {
				a[i].clear();
				for (int j=0; j<i; ++j) {
					a[i].push_back(0);
				}
				for (int j=i; j<n; ++j) {
					a[i].push_back(query(i, j));
				}
			}
			ret.clear();
			for (int i=0; i<n; ++i) {
				ans[i] = -1;
			}
			for (int i=0; i<n; ++i) {
				used[i] = false;
			}
			for (int i=0; i<n; ++i) {
				for (int j=i+1; j<n; ++j) {
					if(a[i][j]!=a[i][j-1]) {
						ans[j] = a[i][j-1];
						used[ans[j]] = true;
					}
				}
			}
			for (int j=0; j<n; ++j) {
				for (int i=j-1; i>=0; --i) {
					if (a[i][j]!=a[i+1][j]) {
						ans[i] = a[i+1][j];
						used[ans[i]] = true;
					}
				}
			}
			for (int i=0; i<n; ++i) {
				if (ans[i]==-1) {
					for (int j = 0; j<n; ++j) {
						if (!used[j]) {
							ans[i]=j;
							used[j] = true;
							break;
						}
					}
				}
			}
			for (int i=0; i<n; ++i) {
				ret.push_back(ans[i]);
			}
		} else if (c==9||c==10) {

		}
		return ret;
	}
}

void init(int a, int b) {
	uerror::init(a, b);
}
std::vector<int> perm(int n) {
	return uerror::perm(n);
}

