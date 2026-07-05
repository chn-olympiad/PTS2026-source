#include "perm.h"
#include <bits/stdc++.h>

void init(int c, int t) {
    return;
}

std::vector<int> infoPre, infoSuf;

int qryInfoV(int l, int r, int n) {
	if (infoPre[r] == -1) {
		infoPre[r] = query(0, r);
	}
	if (infoSuf[l] == -1) {
		infoSuf[l] = query(l, n - 1);
	}
	return std::min(infoPre[r], infoSuf[l]);
}

std::vector<int> perm(int n) {
	std::vector<int> ans;
	for (int i = 0; i < n; ++ i) {
		ans.push_back(-1);
	}
	infoPre = ans;
	infoSuf = ans;
	
	infoPre[n - 1] = n;
	infoSuf[0] = n;
	
	int p = 0;
	for (int i = n - 1; i >= 0; -- i) {
		if (infoPre[i] == -1) {
			infoPre[i] = query(0, i);
		}
		if (infoPre[i] == 0) {
			p = i + 1;
			break;
		}
	}
	
	ans[p] = 0;
	int l = p;
	int r = p;
	int cur = 1;
	std::vector<int> st;
	while (r - l + 1 < n) {
		int nxt = -1;
		if (l == 0) {
			nxt = 1;
		} else if (r == n - 1) {
			nxt = 0;
		} else if (qryInfoV(l, n - 1, n) == cur) {
			nxt = 0;
		} else {
			nxt = 1;
		}
		if (nxt == 0) {
			int x = qryInfoV(l - 1, r, n);
			if (x > cur) {
				ans[l - 1] = cur;
				for (int i = cur + 1; i < x; ++ i) {
					ans[st.back()] = i; st.pop_back();
				}
			} else {
				st.push_back(l - 1);
			}
			l --; cur = x;
		} else {
			int x = qryInfoV(l, r + 1, n);
			if (x > cur) {
				ans[r + 1] = cur;
				for (int i = cur + 1; i < x; ++ i) {
					ans[st.back()] = i; st.pop_back();
				}
			} else {
				st.push_back(r + 1);
			}
			r ++; cur = x;
		}
	}
	
	return ans;
}
