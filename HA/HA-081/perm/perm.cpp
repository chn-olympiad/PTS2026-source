/*
 * 2026:Interaction!
 * 
 * L can ask H about the MEX of one of the subarrays. The L should give
 * a permutation whose MEX of ALL the subarrays is equal to the oringal
 * permutation.
 * 
 * the MEX of 0 is 1, so 0 should be on its oringal position.
 * 
 * Obviously, 正解的询问次数 O(n) 的（中文输入法怎么突然好了）。
 * 
 * 暴力怎么打？如果我们现在已经知道所有子段的 MEX，能不能直接还原出一个可能的排列？
 * 
 * 我会性质 B 了，但是很不幸地带一个老哥。至于性质 A，让我再想想。
 * 
 * 别忘了，这道题并不要求输出原排列，只需要保证每个子段的 MEX 和原排列一样即可。
 * */

#include <bits/stdc++.h>
#include "perm.h"
typedef long long ll;
const int INF = 0x3f3f3f3f, _INF = 0xc0c0c0c0;
const ll LLINF = 0x3f3f3f3f3f3f3f3f, _LLINF = 0xc0c0c0c0c0c0c0c0;

const int N = 1e2+10;

int C, T, _n;
void init(int c, int t) {
	C = c;
}

int mex[N][N], p[N], currP[N], currMex[N][N];
bool vis[N];
std::vector<int> res;

void find(int &currL, int &currR, int target) {
	if (query(0, currR) >= target + 1) { // 往左
		std::cerr << "left\n";
		std::cerr << "currL=" << currL << " currR=" << currR << '\n';
		int l = 0, r = currL;
		while (l < r) {
			//std::cerr << l << ' ' << r << "left\n";
			int mid = (l + r + 1) >> 1;
			if (query(mid, currR) >= target + 1) {
				l = mid;
			} else r = mid - 1;
		}
		currL = l;
		res[currL] = target;
		std::cerr << "put " << target << " on " << currL << '\n';
	} else {
		std::cerr << "right\n";
		std::cerr << "currL=" << currL << " currR=" << currR << '\n';
		int l = currR, r = _n - 1;
		while (l < r) {
			//std::cerr << l << ' ' << r << "right\n";
			int mid = (l + r) >> 1;
			if (query(currL, mid) >= target + 1) {
				r = mid;
			} else l = mid + 1;
		}
		currR = r;
		res[currR] = target;
		//std::cerr << "put " << target << " on " << currR << '\n';
	}
}

void solveB() {
	res.clear();
	res.resize(_n);
	// 先找 0
	int l = 0, r = _n - 1;
	while (l < r) {
		//std::cerr << l << ' ' << r << "left\n";
		int mid = (l + r) >> 1;
		if (query(0, mid) >= 1) {
			r = mid;
		} else l = mid + 1;
	}
	int currL = r, currR = r;
	for (int i = 1; i < _n; i++) {
		find(currL, currR, i);
	} 
}

std::vector<int> perm(int n) {
	_n = n;
	if (C == 11 || C == 12) {
		solveB();
		return res;
	}
	//std::cerr << "here\n";
	int pos0 = 0;
	for (int l = 0; l < n; l++) {
		for (int r = l; r < n; r++) {
			mex[l][r] = query(l, r);
			if (l == r && mex[l][r] == 1) pos0 = l;
			
		}
	}
	//std::cerr << "pos0=" << pos0 << '\n';
	
	for (int i = 0; i < n - 1; i++) {
		p[i] = i + 1;
	}
	do {
		for (int i = 0; i < pos0; i++) {
			currP[i] = p[i];
		}
		currP[pos0] = 0;
		for (int i = pos0 + 1; i < n; i++) {
			currP[i] = p[i - 1];
		}
		//for (int i = 0; i < n; i++) std::cerr << currP[i] << ' ';
		//std::cerr << '\n';
		bool OK = true;
		for (int l = 0; l < n; l++) {
			memset(vis, 0, sizeof(bool) * n);
			bool ok = true;
			for (int r = l; r < n; r++) {
				vis[currP[r]] = true;
				if (r == l && r != pos0) currMex[l][r] = 0;
				else if (r == l) currMex[l][r] = 1;
				else {
					currMex[l][r] = currMex[l][r-1];
					//bool ok = true;
					for (int i = currMex[l][r-1]; i < n; i++) {
						if (vis[i]) currMex[l][r] = i + 1;
						else break;
					}
				}
				if (currMex[l][r] != mex[l][r]) {
					ok = false;
					break;
				}
			}
			if (!ok) {
				OK = false;
				break;
			}
		}
		if (OK) {
			std::vector<int> res;
			for (int i = 0; i < n; i++) res.push_back(currP[i]);
			return res;
		}
	} while (std::next_permutation(p, p + n - 1));
	
	//std::cerr << "Not found!\n";
	//return {4, 2, 3, 5, 0, 1};
	//return v;
}
