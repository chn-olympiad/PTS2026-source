#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <vector>
#include <set>
#include <map>
#include <queue>

#define FILENAME "recollector"
#define int long long
#define MODNUM (998244353ll)
#define mod(x) ((x) % MODNUM)

int qread() {
	int val = 0; char c; int flag = 1;
	while (isspace(c = getchar()));
	if (c == '-') {
		flag = -1;
		c = getchar();
	}
	do val = (val << 1) + (val << 3) + (c - '0');
	while (isdigit(c = getchar()));
	return val * flag;
}
char qbuf[100];
void qwrite(int val) {
	if (val < 0) {
		putchar('-');
		val = -val;
	}
	if (val < 10) {
		putchar('0' + val);
		return;
	}
	int n = 0;
	do {
		int d = val / 10;
		qbuf[n++] = val - (d << 1) - (d << 3) + '0';
		val = d;
	} while (val);
	while (n--) {
		putchar(qbuf[n]);
	}
}
inline bool checkchar(char c) {
	return isspace(c) || c == EOF;
}
int readstr(char *s) {
	int n = 0; char c;
	while (isspace(c = getchar()));
	do s[n++] = c; while (!checkchar(c = getchar()));
	return n;
}

inline int &add(int &x, int y) {
	x = mod(x + y);
	return x;
}
inline int &mul(int &x, int y) {
	x = mod(x * y);
	return x;
}
int qpow(int b, int p) {
	int ans = 1;
	while (p) {
		if (p & 1) {
			ans = mod(ans * b);
		}
		b = mod(b * b);
		p >>= 1;
	}
	return ans;
}
inline int inverse(int b) {
	return qpow(b, MODNUM - 2);
}

#define MAXN (5000+6)
#define MAXM (MAXN << 1)

int n;
int head[MAXN];
int next[MAXM], point[MAXM];
int ecount = 2;

void add_sin(int u, int v) {
	next[ecount] = head[u];
	head[u] = ecount;
	point[ecount] = v;
	++ecount;
}
void add_dbl(int x, int y) {
	add_sin(x, y);
	add_sin(y, x);
}
void clear();

int inv[MAXN];
int P[MAXN], Q[MAXN][MAXN],
	T[MAXN][MAXN], T2[MAXN][MAXN], Cur[MAXN], Cur2[MAXN], newT[MAXN],
	siz[MAXN], par[MAXN],
	maxdep[MAXN], dep[MAXN], len[MAXN];

void dfs1(int u, int p) {
	siz[u] = 1;
	par[u] = p;
	for (int e = head[u]; e; e = next[e]) {
		int v = point[e];
		if (v == p) continue;
		dep[v] = dep[u] + 1;
		dfs1(v, u);
		siz[u] += siz[v];
		maxdep[u] = std::max(maxdep[u], maxdep[v]);
	}
	maxdep[u] = std::max(maxdep[u], dep[u]);
	len[u] = maxdep[u] - dep[u] + 1;
//	printf("siz[%lld] = %lld, cnt[%lld] = %lld\n", u, siz[u], u, cnt[u]);
}

int chs[MAXN], cl;
inline bool compare(int x, int y) {
	return len[x] > len[y];
}
void dfs2(int u) {
	if (siz[u] == 1) {
		Q[u][1] = 1;
	}
	for (int e = head[u]; e; e = next[e]) {
		int v = point[e];
		if (v == par[u]) continue;
//		printf("%lld -> %lld\n", u, v);
		dfs2(v);
	}
	
	cl = 0;
	for (int e = head[u]; e; e = next[e]) {
		int v = point[e];
		if (v == par[u]) continue;
		chs[++cl] = v;
	}
	std::sort(chs + 1, chs + cl + 1, compare);
	
	int const CLRSIZ = (siz[u] + 1) * sizeof(int);
	
//	printf("NOW SOLVING %lld(%lld children)\n", u, cl);
	
	int cur = 0;
	memset(T[0], 0, CLRSIZ);
	T[0][0] = 1;
	Cur[0] = 0;
	for (int idx = 1; idx <= cl; ++idx) {
		memset(T[idx], 0, CLRSIZ);
		int v = chs[idx];
		for (int s = cur; s >= 0; --s) {
			for (int d = 1; d <= len[v]; ++d) {
				add(T[idx][s + d], mod(T[idx - 1][s] * Q[v][d]));
			}
			
		}
		cur += len[v];
		Cur[idx] = cur;
		
//		for (int s = 0; s <= cur; ++s) {
//			printf("T[%lld][%lld] = %lld\n", idx, s, T[idx][s]);
//		}
	}
	
	cur = 0;
	memset(T2[cl + 1], 0, CLRSIZ);
	T2[cl + 1][0] = 1;
	Cur2[cl + 1] = 0;
	for (int idx = cl; idx >= 1; --idx) {
		memset(T2[idx], 0, CLRSIZ);
		int v = chs[idx];
		for (int s = cur; s >= 0; --s) {
			for (int d = 1; d <= len[v]; ++d) {
				add(T2[idx][s + d], mod(T2[idx + 1][s] * Q[v][d]));
			}
		}
		cur += len[v];
		Cur2[idx] = cur;
//		for (int s = 0; s <= cur; ++s) {
//			printf("T2[%lld][%lld] = %lld\n", idx, s, T2[idx][s]);
//		}
	}
	
	for (int idx = 1; idx <= cl; ++idx) {
		int v = chs[idx];
		P[v] = 0;
		memcpy(newT, T[idx - 1], CLRSIZ);
		if (idx < cl) {
			for (int s = Cur[idx - 1]; s >= 0; --s) {
				if (newT[s] == 0) continue;
				for (int d = Cur2[idx + 1]; d >= 1; --d) {
					add(newT[s + d], mod(newT[s] * T2[idx + 1][d]));
				}
				newT[s] = 0;
			}
		}
		int mycur = cur - len[v];
//		printf("---- For %lld(index %lld, parent %lld) ----\n", v, idx, u);
//		for (int s = 0; s <= mycur; ++s) {
//			printf("newT[%lld] = %lld\n", s, newT[s]);
//		}
		
		for (int s = 0; s <= mycur; ++s) {
			if (newT[s] == 0) continue;
			for (int d = 1; d <= len[v]; ++d) {
				int p1 = mod(Q[v][d] * newT[s]);
				int p2 = mod(inv[s + d] * d);
				int mulp = mod(p1 * p2);
				add(P[v], mulp);
				add(Q[u][d + 1], mulp);
//				printf("At s=%lld, d=%lld, P[%lld] = %lld, Q = %lld\n", s, d, v, P[v], Q[v][d]);
			}
		}
		
//		printf("P[%lld] = %lld\n", v, P[v]);
	}
}

signed main() {
	freopen(FILENAME ".in", "r", stdin);
	freopen(FILENAME ".out", "w", stdout);
	
	int C = qread();
	int T = qread();
	for (int i = 1; i < MAXN; ++i) {
		inv[i] = inverse(i);
	}
	for (int t = 1; t <= T; ++t) {
//		printf("%lld\n", inv(qread()));
		n = qread();
		clear();
		for (int i = 1; i < n; ++i) {
			add_dbl(qread(), qread());
		}
		dfs1(1, 0);
		dfs2(1);
		int ans = 0;
		for (int v = 2; v <= n; ++v) {
			add(ans, mod((MODNUM + 1 - P[v]) * siz[v]));
		}
		qwrite(ans);
		putchar('\n');
	}
	
#ifdef freopen
//	for	(;;) {
//		printf("%lld\n", mod(qread() * inverse(qread())));
//	}
#endif
	
	fclose(stdin);
	fclose(stdout);
	return 0;
}

void clear() {
	memset(head, 0, sizeof(int) * (n + 1));
	memset(maxdep, 0, sizeof(int) * (n + 1));
	memset(P, 0, sizeof(int) * (n + 1));
	for (int u = 1; u <= n; ++u) {
		memset(Q[u], 0, sizeof(int) * (n + 1));
		memset(T[u], 0, sizeof(int) * (n + 1));
		memset(T2[u], 0, sizeof(int) * (n + 1));
	}
	siz[0] = 0;
	par[1] = 0;
	dep[1] = 0;
	ecount = 2;
}

/*
0 1
5
1 2
1 3
2 4
2 5

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

0 1
10
1 2
2 3
2 6
6 7
1 4
4 5
4 8
9 8
10 1

0 1
13
1 2
2 3
2 4
4 5
1 6
6 7
6 8
8 9
1 10
10 11
10 12
12 13

0 1
8
1 2
2 3
3 4
4 5
3 6
6 7
7 8

0 1
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4
*/