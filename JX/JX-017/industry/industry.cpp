#include <bits/stdc++.h>
using namespace std;
char *p1, *p2, buf[1 << 20];
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 20, stdin), p1 == p2) ? EOF : *p1 ++)
template <typename T> inline void read(T &u) {
	u = 0; bool fl = 0; char c = gc();
	while (!isdigit(c)) fl |= c == '-', c = gc();
	while (isdigit(c)) u = (u << 3) + (u << 1) + (c ^ 48), c = gc();
	if (fl) u = ~(u - 1);
}
template <typename T> inline void write(T u) {
	static int stk[40], top = 0; if (u < 0) putchar('-'), u = ~(u - 1);
	while (u) stk[++ top] = u % 10, u /= 10;
	if (!top) putchar('0');
	while (top) putchar(stk[top --] ^ 48);
	return putchar('\n'), void();
}
#define lowbit(i) (i & (-i))
#define eb emplace_back
typedef unsigned long long ull;
typedef long long ll;
const int N = 1e5 + 5;
int n, q; vector <int > G[N];
int du[N];
inline void add(int u, int v) { G[u].emplace_back(v), G[v].emplace_back(u); }
int dep[N], dfn[N], num, fa[20][N];
inline void dfs(int u, int f) {
	dep[u] = dep[fa[0][dfn[u] = ++ num] = f] + 1;
	for (auto v : G[u]) if (v != f) dfs(v, u);
}
inline int dmin(int &u, int &v) { return dfn[u] < dfn[v] ? u : v;}
inline int LCA(int u, int v) {
	if (u == v) return u;
	u = dfn[u], v = dfn[v];
	if (u > v) swap(u, v);
	++ u; int k = 31 - __builtin_clz(v - u + 1);
	return dmin(fa[k][u], fa[k][v - (1 << k) + 1]);
}
signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int c; read(c);
	read(n);
	for (int i = 1, u, v; i < n; ++ i) read(u), read(v), add(u, v), du[u] ++, du[v] ++;
	int rt = 0;
	for (int i = 1; i <= n; ++ i) if (du[i] == n - 1) rt = i;
	dfs(1, 0);
	for (int j = 1; j <= 18; ++ j)
		for (int i = 1; i <= n; ++ i) if (i + (1 << (j - 1)) <= n) fa[j][i] = dmin(fa[j - 1][i], fa[j - 1][i + (1 << (j - 1))]);
	read(q);
	for (int i = 1, s, t, ox, oy, r; i <= q; ++ i) {
		read(s), read(t), read(ox), read(oy), read(r);
		int len = dep[s] + dep[t] - 2 * dep[LCA(s, t)] + 1;
		// if (i == 508) cerr << s << ' ' << t << ' ' << ox << ' ' << oy << ' ' << r << '\n';
		if (s == t) write(1);
		else {
			if (r == 1) write((ox && oy) ? len : (ox || oy));
			else if (rt) {
				if (r >= 3) write(1ll * (ox ? len : 1) * (oy ? len : 1));
				else {
					if (len == 2) write(1ll * (ox ? len : 1) * (oy ? len : 1));
					else {
						int res = 0;
						if (ox && oy) write(len * len - (len - 1));
						else if (ox) write(2); else if (oy) write(2);
						else write(0);
					}
				}
			}
		}
	}
}