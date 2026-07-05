#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int MAXN = 8;
int id[MAXN + 5][MAXN + 5], xi[MAXN * MAXN + 5], yi[MAXN * MAXN + 5];
int c[50], dp[(1 << 28) + 5];
bitset<(1 << 8) + 5> ct[28], tb;
void init(int c, int t) {}
inline void insert(int x, int t) {
	tb.reset();
	tb[t] = 1;
	for (int i = 27; i >= 0; i --) {
		if (c[i]) x ^= c[i], tb ^= ct[i];
		else if (x >> i & 1) {
			c[i] = x;
			ct[i] = tb;
		}
	}
}
inline int lowbit(int x) {
	return x & -x;
}
void starmap(int n, int m, int K, int p, std::vector<int> u, std::vector<int> v) {
	int nn = 0;
	for (int i = 1; i <= n; i ++) {
		for (int j = 1; j < i; j ++) {
			xi[nn] = i;
			yi[nn] = j;
			id[i][j] = nn;
			nn ++;
		}
	}
	int ost = 0;
	for (int i = 0; i < m; i ++) {
		//printf(" %d\n", id[max(u[i], v[i])][min(u[i], v[i])]);
		ost |= 1 << id[max(u[i], v[i])][min(u[i], v[i])];
	}
	memset(c, 0, sizeof(c));
	for (int i = 1; i <= n; i ++) ct[i].reset();
	for (int i = 0; i < (1 << n); i ++) {
		if (__builtin_popcount(i) != K) continue;
		int st = 0;
		for (int j = 1; j <= n; j ++) {
			if (i >> (j - 1) & 1 ^ 1) continue;
			for (int k = 1; k < j; k ++) {
				if (k == j || (i >> (k - 1) & 1 ^ 1)) continue;
				st |= 1 << id[j][k];
			}
		}
		fflush(stdout);
		insert(st, i);
	}
	//printf("%d\n", ost);
	dp[0] = ost;
	for (int i = 1; i < (1 << 28); i ++) {
		dp[i] = dp[i ^ lowbit(i)] ^ c[__lg(lowbit(i))];
	}
	int mx = 0, mxid = 0;
	for (int i = 1; i < (1 << 28); i ++) {
		int p = __builtin_popcount(dp[i]);
		if (p > mx) {
			mx = p;
			mxid = i;
		}
	}
	report(mx);
	//return;
	bitset<(1 << 8) + 5> ftb;
	for (int i = 0; i < 28; i ++) {
		if (mxid >> i & 1) ftb ^= ct[i];
	}
	for (int i = 0; i < (1 << n); i ++) {
		if (ftb[i]) {
			//printf("%d\n", i);
			vector<int> a;
			for (int j = 1; j <= n; j ++) if (i >> (j - 1) & 1) a.push_back(j);
			//putchar('\n');
			invert(a);
		}
	}
}
