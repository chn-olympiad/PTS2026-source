// rp++
/*
我常常追忆过去。
结果发现我没有过去。/yiw
我们都有一个美好的未来😀，哈哈哈
*/
/*
 * @author HN-0076
 * @description 什么鬼东西这么难写
*/
#include <bits/stdc++.h>

#define file(s)\
	freopen(#s".in", "r", stdin), freopen(#s".out", "w", stdout);

using i64 = long long;
using ull = unsigned long long;

inline int read() {
	register int x = 0, sgn = 1;
	register char ch = getchar_unlocked();
	for (; !isdigit(ch); ch = getchar_unlocked()) {
		if (ch == '-') {
			sgn = -1;
		}
		if (ch == EOF) {
			return EOF;
		}
	}
	for (; isdigit(ch); ch = getchar_unlocked()) {
		x *= 10;
		x += ch - '0';
	}
	return x * sgn;
}

constexpr int N = 5e3 + 5;
constexpr int mod = 998244353;

template <typename _T> 
void swap(_T &a, _T &b) {a += b; b = a - b; a = a - b;}
template <typename _T>
_T max(_T &a, _T &b) {return (a > b) ? a : b;}
template <typename _T>
_T min(_T &a, _T &b) {return (a < b) ? a : b;}

class Graph{
	public:
	typedef struct Edge{
		int x, nx;
		i64 pm, pz;
	}eg;
	eg e[N << 1];
	int num, head[N];
	void add_edge(int from, int to) {
		e[++num] = {to, head[from], 1, 0};
		head[from] = num;
	}
	void add(int u, int v) {
		add_edge(u, v);
		add_edge(v, u);
	}
	void reset() {
		memset(e, 0, sizeof(e));
		memset(head, 0, sizeof(head));
		num = 0;
	}
};
// 防止炸空间，使用 static
static Graph g;

i64 inv[N];

i64 qp(i64 a, i64 b) {
	i64 res = 1;
	while (b) {
		if (b & 1) {
			res *= a;
			res %= mod;
		}
		a *= a;
		a %= mod;
		b >>= 1;
	}
	return res;
}

void init() {
	for (int i = 1; i < N; i++) {
		inv[i] = (qp(i, mod - 2) % mod);
	}
	return ;
}

void yf(i64 &m, i64 &z) {
	i64 _g = std::__gcd(m, z);
	if (_g == 0) {
		return ;
	}
	z /= _g;
	m /= _g;
	return ;
}

// 计算分数+分数
void faf(i64 &am, i64 &az, i64 &bm, i64 &bz) {
	if (am == 1) {
		swap(am, bm);
		swap(az, bz);
	}
	az *= bm;
	az += bz * am;
	am *= bm;
	yf(am, az);
}

// 计算分数/分数
void fdf(i64 &am, i64 &az, i64 &bm, i64 &bz) {
	am *= bz, az *= bm;
	yf(am, az);
}

// 分数*整数
void ftn(i64 &am, i64 &az, i64 n) {
	az *= n;
	yf(am, az);
}

// 分数+整数
void fan(i64 &am, i64 &az, i64 n){
	az += n * am;
}

int stsz[N];
i64 lm[N], lz[N], p[N], son[N], sm[N], sz[N], ansm = 1, ansz = 0;

void dfslp(int u, int fa) {
	stsz[u] = 1;
	lm[u] = 1;
	lz[u] = 0;
	bool flag = false;
	for (int i = g.head[u], v = g.e[i].x; i; i = g.e[i].nx, v = g.e[i].x) {
		if (v == fa) {
			continue;
		}
		flag = true;
		dfslp(v, u);
		stsz[u] += stsz[v];
		p[u] += p[v];
		// 计算 $\sum{l_u + 1} \times p_v$
		i64 tmpm = lm[v], tmpz = lz[v];
		ftn(tmpm, tmpz, p[v]);
		faf(lm[u], lz[u], tmpm, tmpz);
		son[u]++;
	}
	// 叶子节点
	if (!flag) {
		lm[u] = 1;
		lz[u] = 1;
		p[u] = 1;
		return ;
	}
	sm[fa] = 1;
	lm[u] *= p[u];
	yf(lm[u], lz[u]);
	faf(sm[fa], sz[fa], lm[u], lz[u]);
	return ;
}

void dfsep(int u, int fa) {
	for (int i = g.head[u], v = g.e[i].x; i; i = g.e[i].nx, v = g.e[i].x) {
		if (v == fa) {
			continue;
		}
		g.e[i].pm = lm[v];
		g.e[i].pz = lz[v];
		fdf(g.e[i].pm, g.e[i].pz, sm[u], sm[u]);
		g.e[i].pm = g.e[i].pm - g.e[i].pz;
		ftn(g.e[i].pm, g.e[i].pz, stsz[v]);
		dfsep(v, u);
		faf(ansm, ansz, g.e[i].pm, g.e[i].pz);
	}
	return ;
}

void work() {
	int n = read();
	for (int i = 1; i < n; i++) {
		int u = read(), v = read();
		g.add(u, v);
	}
	dfslp(1, 0);
	dfsep(1, 0);
	//printf("%lld %lld\n", ansm, ansz);
	printf("%lld\n", (inv[ansm] * ansz) % mod);
	return ;
}

int main() {
	file(recollector);
	init();
	//for (int i = 1; i <= N; i++) {
	//	printf("%lld\n", inv[i]);
	//}
	int c = read(), t = read();
	while (t--) {
		g.reset();
		memset(p, 0, sizeof(p));
		memset(lm, 0, sizeof(lm));
		memset(lm, 0, sizeof(lz));
		memset(son, 0, sizeof(son));
		memset(sm, 0, sizeof(sm));
		memset(sz, 0, sizeof(sz));
		ansm = 1, ansz = 0;
		work();
	}
	return 0;
}

/*
9:40 得到思路， 估计是绿+
10:21 算了，硬着头皮写吧，万一对了呢
11:55 发现伪了，代码还调不动（写太长了）
12:53 发现改一下或许就对了？
13:07 为什么还是不对！！！！！要不只得个特殊性质分？
13:29 彳亍。死因：调不出代码+没想出正解😭😭😭😭😭😭😭😭😭😭（ps:防止特殊性质过不了我特意新开了文件调试）
*/