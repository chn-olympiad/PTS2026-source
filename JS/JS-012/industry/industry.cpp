// Fairy Tale.

#include <bits/stdc++.h>
using std::cin; using std::cout;
using std::cerr; using std::endl;
using std::min; using std::max;
using std::vector; using std::sort;

namespace FastIO {
	int fastio_digit[67], fastio_len = 0;
	template <typename T> inline T read() { T x = 0; int w = 0, ch = getchar(); while (!isdigit(ch)) w |= (ch == '-'), ch = getchar(); while (isdigit(ch)) x = x * 10 + (ch ^ '0'), ch = getchar(); return w ? -x : x; }
	template <typename T> inline void write(T x) { do fastio_digit[++fastio_len] = (int)(x % 10), x /= 10; while (x != 0); while (fastio_len != 0) putchar(fastio_digit[fastio_len--] ^ '0'); }
	template <typename T> inline void print(T x) { if (x < 0) putchar('-'), x = -x;  write<T>(x); }
	template <typename T> inline void print(T x, char end) { print<T>(x), putchar(end); }
}; using namespace FastIO;

using ll = long long;
using u32 = uint32_t;
using u64 = uint64_t;
constexpr int INF = 0x3f3f3f3f;

#define MAXN 100005
#define MAXM 100005
std::vector<int> e[MAXN];
int sz[MAXN], top[MAXN], dep[MAXN];
std::bitset<MAXN> isTop;
inline int getTop(int x) { return isTop[x] ? x : top[x]; }

void DFS1(int u, int fa) {
	sz[u] = 1;
	for (int v : e[u]) if (v != fa) 
		dep[v] = dep[u] + 1, DFS1(v, u), sz[u] += sz[v];
}
void DFS2(int u, int fa) {
	int hson = 0;
	for (int v : e[u]) if (v != fa && sz[v] > sz[hson]) hson = v;
	if (hson == 0) return;
	top[hson] = getTop(u), DFS2(hson, u);
	for (int v : e[u]) if (v != fa && v != hson) 
		top[v] = u, isTop.set(v), DFS2(v, u);
}
int lca(int x, int y) {
	int tx = getTop(x), ty = getTop(y);
	while (tx != ty) {
		if (dep[tx] < dep[ty]) std::swap(tx, ty), std::swap(x, y);
		x = top[tx], tx = getTop(x);
	}
	return dep[x] < dep[y] ? x : y;
}

namespace SlowSolve {
#define MAXN2 2001
#define MAXS2 ((MAXN2) * 3 + 1)
#define MAXW 100000001
	int id[MAXN2][MAXN2], cntI = 0;
	int cmp[MAXS2][MAXS2], rei[MAXS2], rej[MAXS2];
	int realid[MAXN2];
	void DFS(int u, int fa) {
		realid[u] = id[u][fa];
		for (int v : e[u]) if (v != fa) DFS(v, u);
	}
	
	int chu[MAXW], chv[MAXW], szu = 0, szv = 0;
	void solve(int n) {
		for (int i = 1, u, v; i < n; ++i) {
			u = read<int>(), v = read<int>();
			e[u].push_back(v), e[v].push_back(u);
		}
		for (int i = 1; i <= n; ++i) {
			id[i][0] = ++cntI, rei[cntI] = i, rej[cntI] = 0;
			sort(e[i].begin(), e[i].end());
			for (int j : e[i]) 
				id[i][j] = ++cntI, rei[cntI] = i, rej[cntI] = j;
		}
		for (int x = 1; x <= cntI; ++x) 
			for (int y = 1; y <= cntI; ++y)
				cmp[x][y] = (x == y ? 0 : -2);
		// -1: x < y; 0: x = y; 1: x > y.
		auto comp = [&](auto &&self, int i, int j) -> int {
			if (cmp[i][j] != -2) return cmp[i][j];
			if (cmp[j][i] != -2) return cmp[i][j] = -cmp[j][i];
			int u = rei[i], v = rei[j];
			int Lu = szu + 1, Lv = szv + 1;
			for (int w : e[u]) if (w != rej[i]) chu[++szu] = id[w][u];
			for (int w : e[v]) if (w != rej[j]) chv[++szv] = id[w][v];
			int Ru = szu, Rv = szv;
			// cerr << "cmp " << i << ' ' << j << endl;
			// if (Lu > Ru && Lv > Rv) return cmp[i][j] = 0;
			// if (Lu > Ru) return cmp[i][j] = 1;
			// if (Lv > Rv) return cmp[i][j] = -1;
			sort(chu + Lu, chu + Ru + 1, [&](int p, int q) -> bool { return self(self, p, q) == 1; });
			sort(chv + Lv, chv + Rv + 1, [&](int p, int q) -> bool { return self(self, p, q) == 1; });
			int s = min(Ru - Lu + 1, Rv - Lv + 1);
			for (int k = 0; k < s; ++k) if (self(self, chu[Lu + k], chv[Lv + k]) != 0) 
				return cmp[i][j] = cmp[chu[Lu + k]][chv[Lv + k]];
			return cmp[i][j] = (Ru - Lu == Rv - Lv ? 0 : Ru - Lu > Rv - Lv ? 1 : -1);
		};
		int m = read<int>();
		for (int _ = 1, x, y, ox, oy, r; _ <= m; ++_) {
			x = read<int>(), y = read<int>(), ox = read<int>(), oy = read<int>(), r = read<int>();
			DFS(x, 0); int rank = 1;
			for (int i = 1; i <= n; ++i) 
				szu = szv = 0, rank += (comp(comp, realid[i], realid[y]) == 1);
			print((int)(rank <= r), '\n');
		}
		exit(0);
	}
#undef MAXN2
};

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int c = read<int>(), n = read<int>();
	if (n <= 2000) SlowSolve::solve(n);
	for (int i = 1, u, v; i < n; ++i) {
		u = read<int>(), v = read<int>();
		e[u].push_back(v), e[v].push_back(u);
	}
	DFS1(1, 0), isTop.set(1), DFS2(1, 0);
	int m = read<int>();
	for (int _ = 1, x, y, ox, oy, r; _ <= m; ++_) {
		x = read<int>(), y = read<int>(), ox = read<int>(), oy = read<int>(), r = read<int>();
		if (r == 1) {
			if (x == y) print(1, '\n');
			else if (ox == 1 && oy == 1) print(dep[x] + dep[y] - 2 * dep[lca(x, y)] + 1, '\n');
			else if (ox == 1 || oy == 1) print(1, '\n');
			else print(0, '\n');
			continue;
		}
	}
	return (c ^ c);
}
