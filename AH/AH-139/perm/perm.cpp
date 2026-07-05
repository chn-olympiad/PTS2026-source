#include "perm.h"
#include <bits/stdc++.h>

const int MAXN = 30005;

int jud;
int ans[MAXN];
int used[MAXN];

struct Solve1 {
	int pnt;
	
	void Solve(int n) {
		pnt = 0;
		memset( ans, -1, sizeof(ans) );
		memset( used, 0, sizeof(used) );
		ans[0] = 0;
		used[0] = 1;
		
		int now = 1;
		for (int i = 1; i < n; ++i) {
			int q = query(0, i);
			if (q > now) {
				ans[i] = now;
				used[now] = 1;
			}
			now = q;
		}
		for (int i = 1; i < n; ++i) 
			if (ans[i] == -1) {
				while (used[pnt]) ++pnt;
				ans[i] = pnt;
				used[pnt] = 1;
			}
		//for (int i = 0; i < n; ++i) printf("%d ", ans[i]);
		//printf("\n");
	}
};

struct Solve2 {
	void Solve(int n) {
		memset( ans, 0, sizeof(ans) );
		memset( used, 0, sizeof(used) );
		int i;
		for (i = n - 1; i >= 0; --i) {
			ans[i] = query(0, i - 1);
			used[ ans[i] ] = 1;
			if (ans[i] == 0) break;
		}
		
		int pnt = n - 1;
		for (int j = 0; j < i; ++j) {
			while ( used[pnt] ) --pnt;
			ans[j] = pnt;
			used[pnt] = 1;
		}
		
		for (int i = 0; i < n; ++i) printf("%d ", ans[i]);
		printf("\n");
	}
};

struct Solve3 {
	void Solve(int n) {
		memset( ans, -1, sizeof(ans) );
		int l = -1, r = n;
		while (l + 1 < r) {
			int mid = (l + r) >> 1;
			if ( query(0, mid) > 0 ) r = mid;
			else l = mid;
		}
		std::deque<int> Q;
		l = r;
		ans[l] = 0;
		
		int now = 1;
		while (l != 0 || r != n - 1) {
			int oldnow = now;
			if ( query(l, n - 1) > now ) {
				while (1) {
					++r;
					int q = query(l, r);
					if (q > now) {
						ans[r] = now;
						now = q;
						break;
					}
					Q.push_back(r);
				}
			}
			else {
				while (1) {
					--l;
					int q = query(l, r);
					if (q != now) {
						ans[l] = now;
						now = q;
						break;
					}
					Q.push_front(l);
				}
			}
			for (int i = oldnow + 1; i < now; ++i) {
				int a = Q.front();
				Q.pop_front();
				ans[a] = i;
			}
		}
	}
};

void init(int c, int t) {
	jud = c;
	return;
}

std::vector<int> perm(int n) {
	if (jud == 9 || jud == 10) {
		Solve1 sol;
		sol.Solve(n);
	}
	else if (jud == 11 || jud == 12) {
		Solve2 sol2;
		sol2.Solve(n);
	}
	else {
		Solve3 sol3;
		sol3.Solve(n);
	}
	std::vector<int> Ans;
	for (int i = 0; i < n; ++i) Ans.push_back(ans[i]);
	return Ans;
}
