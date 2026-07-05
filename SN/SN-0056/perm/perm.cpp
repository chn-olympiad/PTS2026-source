#include "perm.h"
#include <bits/stdc++.h>

const int maxn = 65536;

// g++ grader.cpp perm.cpp -o perm -std=c++14 -O2 -static; ./perm
// expected: 65pts

int tc, cnttc;

void init(int c, int t)  {
	tc = c;
	cnttc = t;
}

int premin[maxn], sufmin[maxn];
int ans[maxn];
int backup_n;

int askpremin(int x) {
	if (x < 0) return backup_n;
	if (x >= backup_n - 1) return 0;
	if (premin[x] != -1) return premin[x];
	return premin[x] = query(x + 1, backup_n - 1);
}

int asksufmin(int x) {
	if (x <= 0) return 0;
	if (x >= backup_n) return backup_n;
	if (sufmin[x] != -1) return sufmin[x];
	return sufmin[x] = query(0, x - 1);
}

std::vector<int> perm(int n) {
	backup_n = n;
	for (int i = 0; i < n; i++) 
		premin[i] = sufmin[i] = -1;
		
	// find the position of 0;
	int pos0 = -1;
	for (int i = 0; i < n; i++) {
		premin[i] = askpremin(i);
		if (premin[i] == 0) {
			pos0 = i;
			break;
		}
	}
	
	for (int i = pos0 + 1; i < n; i++) 
		sufmin[i] = asksufmin(i);
		
	for (int i = 0; i < n; i++)
		ans[i] = -1;
	
	int ll = pos0, rr = pos0;
	ans[ll] = 0;
	std::vector<int> em; // empty positions in [ll, rr];
	
	for (int i = 1; i < n; i++) {
		// find the other numbers;
		int befll = ll <= 0 ? n : premin[ll - 1];
		int aftrr = rr >= n - 1 ? n : sufmin[rr + 1];
		
		if (befll != i && aftrr != i) {
			// we can assume that i is in [ll, rr];
			int pos = em.back();
			ans[pos] = i;
			em.pop_back();
		} else if (befll == i) {
			// we can assume that i is in [0, ll - 1];
			// just binary search the first position has sufmin[i] == i
			    // from left;
			int l = 0, r = ll - 1;
			while (l <= r) {
				int mid = (l + r) / 2;
				if (mid < 0) l = mid + 1;
				else if (mid > ll - 1) r = mid - 1;
				else if (premin[mid] == i) r = mid - 1; 
				else l = mid + 1;
			}
			
			int bs = r + 1;
			ans[bs] = i;
			for (int i = bs + 1; i < ll; i++)
				em.push_back(i);
			ll = bs;
		} else {
			// we can assume that i is in [rr + 1, n - 1];
			// as same as before;
			int l = rr + 1, r = n - 1;
			while (l <= r) {
				int mid = (l + r) / 2;
				if (mid < rr + 1) l = mid + 1;
				else if (mid > n - 1) r = mid - 1;
				else if (sufmin[mid] == i) l = mid + 1;
				else r = mid - 1;
			}
			
			int bs = l - 1;
			ans[bs] = i;
			for (int i = rr + 1; i < bs; i++)
				em.push_back(i);
			rr = bs;
		}
	}
	
	std::vector<int> ret;
	for (int i = 0; i < n; i++)
		ret.push_back(ans[i]);
	return ret;
}
