#include <bits/stdc++.h>
#define pii pair<int, int>
#define fir first
#define sec second
#define mk make_pair
#define inf 0x3f3f
using namespace std;

const int N = 155, M = 2010;
int tid, T, n, m;
char s[N];
int lcp[N][N];
pii nxt[N][N][2];
int ans[M * 10], tot;

struct node{
	short len, pre, pl, pr;
	bool flag;
}f[M][N][N][2];

struct sta{
	int k, l, r; bool flag;
};

void print(sta x) {
	node dp = f[x.k][x.l][x.r][x.flag];
	int len = dp.len, k = dp.pre, u = dp.pl, v = dp.pr; bool nf = dp.flag;
	if (!len) return;
	for (int i=0; i<2; ++i)
		if (nxt[u][v][i] == mk(x.l, x.r)) {
			ans[++tot] = i; break;
			//printf("go k %d u %d v %d nf %d + %d -> k %d u %d v %d nf %d\n", k, u, v, nf, i, x.k, x.l, x.r, x.flag);
			//cout << i; break;
		}
	print((sta) {k, u, v, nf});
}

namespace sub1{
	int t[20];
	bool check(int len, int num) {
		for (int i=1; i<=len; ++i) t[i] = ((num >> (i - 1)) & 1);
		bool flag = false;
		for (int i=1; i+n-1<=len; ++i) {
			int res = true;
			for (int j=1; j<=n; ++j)
				if (s[j] - '0' != t[i + j - 1]) {
					res = false; break;
				}
			if (res) {
				flag = true; break;
			}
		}
		if (!flag) return false;
		int sum = 0;
		for (int i=1; i<=len; ++i) {
			int lcp = 0;
			while (1 + lcp <= n && i + lcp <= len && s[1 + lcp] - '0' == t[i + lcp]) ++lcp;
			if (lcp == n) sum += n - 1;
			else if (s[lcp + 1] == '0') sum += lcp;
			else sum += len - i + 1;
		}
		return sum == m;
	}
	void solve() {
		for (int len=n; len<=15; ++len)
			for (int i=0; i<(1<<len); ++i) if (check(len, i)) {
				for (int j=0; j<len; ++j) printf("%d", (i >> j) & 1);
				putchar(10); return;
			}
		printf("Impossible\n");
	}
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	scanf("%d%d", &tid, &T);
	while (T--) {
		scanf("%d%d%s", &n, &m, s + 1);
		if (tid <= 3) {
			sub1 :: solve(); continue;
		}
		memset(lcp, 0, sizeof(lcp));
		for (int i=1; i<=n; ++i) {
			for (int j=i; j<=n; ++j) {
				while (j + lcp[i][j] <= n && s[i + lcp[i][j]] == s[j + lcp[i][j]]) ++lcp[i][j];
			}
			for (int j=1; j<i; ++j) lcp[i][j] = lcp[j][i];
		}
		for (int i=1; i<=n; ++i)
			for (int j=0; j<=n-i+1; ++j)
				for (int x=0; x<2; ++x) {
					pii res(0, 1);
					for (int l=1; l<=n; ++l)
						if (s[l] == '0' + x) res = max(res, mk(1 + min(lcp[l + 1][i], j), l));
					nxt[i][j][x] = mk(res.sec, res.fir);
					//printf("nxt i %d j %d x %d = %d %d\n", i, j, x, res.fir, res.sec);
				}
		for (int i=0; i<=m; ++i)
			for (int j=1; j<=n; ++j)
				for (int k=0; k<=n-j+1; ++k)
					for (int x=0; x<2; ++x)
						f[i][j][k][x].len = inf;
		f[0][1][0][0] = (node) {0, 0, 0, 0};
		queue<sta> q; q.push((sta) {0, 1, 0, 0});
		while (!q.empty()) {
			sta x = q.front(); q.pop();
			for (int y=0; y<2; ++y) {
				pii tmp = nxt[x.l][x.r][y];
				int u = tmp.fir, v = tmp.sec, k = x.k;
				int len = min(v, lcp[1][u]);
				if (len == n) k += n - 1;
				else if (s[len + 1] == '0') k += len;
				else k += f[x.k][x.l][x.r][x.flag].len + 1;
				bool nf = x.flag | (len == n);
				//printf("go k %d i %d j %d flag %d + %d -> k %d i %d j %d flag %d\n", x.k, x.l, x.r, x.flag, y, k, u, v, nf);
				if (k <= m && f[k][u][v][nf].len == inf) {
					node &dp = f[k][u][v][nf];
					dp.len = f[x.k][x.l][x.r][x.flag].len + 1, dp.pre = x.k, dp.pl = x.l, dp.pr = x.r, dp.flag = x.flag;
				//	f[k][u][v][nf] = (node) {f[x.k][x.l][x.r][x.flag].len + 1, x.k, x.l. x.r, x.flag};

					q.push((sta) {k, u, v, nf});
				}
			}
		}
		sta st; int mn = inf;
		for (int i=1; i<=n; ++i)
			for (int j=0; j<=n-i+1; ++j)
				if (f[m][i][j][1].len < mn) {
					mn = f[m][i][j][1].len, st = (sta) {m, i, j, 1};
				}
		if (mn == inf) printf("Impossible\n");
		else {
			tot = 0, print(st);
			for (int i=1; i<=tot; ++i) printf("%d", ans[i]); putchar(10);
			// int sum = 0;
			// for (int i=1; i<=tot; ++i) {
			// 	int len = 0;
			// 	while (1 + len <= n && i + len <= tot && (s[1 + len] - '0') == ans[i + len]) ++len;
			// 	if (len == n) sum += n - 1;
			// 	else if (s[len + 1] == '0') sum += len;
			// 	else sum += tot - i + 1;
			// }
			// assert(sum == m);
		}
	}
	return 0;
}
/*
0 1
1 1
1

0 1
3 9
101
*/