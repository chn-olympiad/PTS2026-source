//GZ-015 遵义市第四中学 蒋晨阳
#include <bits/stdc++.h>
using i8 = signed char;
using u8 = unsigned char;
using i16 = short;
using u16 = unsigned short;
using i32 = int;
using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;
#ifdef _DEBUG
#define DBG(...)	__VA_ARGS__
template <class T>
void dbgImpl(const char*name, T&&t) {
	std::cerr << name << '\t' << t << '\n';
}
template <class T, class... Args>
void dbgImpl(const char*names, T&&t, Args... args) {
	const char*comma = strchr(names, ',');
	if (comma) {
		std::string name(names, comma - names);
		std::cerr << name << '\t' << t << '\n';
		dbgImpl(comma + 1, args...);
	} else std::cerr << names << '\t' << t << '\n';
}
#define DBG_IMPL(...)	(\
	std::cerr << "# line" << __LINE__ << ":\n",	\
	dbgImpl(#__VA_ARGS__, ##__VA_ARGS__),	\
	std::cerr << '\n')
#else
#define DBG(...)	(void)0
void dbgImpl(...) {}
#define DBG_IMPL(...)	(void)0
#endif
template <class T>
std::ostream&operator<<(std::ostream&ouf, const std::vector<T>&arr) {
	ouf << '[';
	for (const auto&t : arr)	ouf << t << ", ";
	ouf << ']';
	return ouf;
}
template <class T, size_t n>
std::ostream&operator<<(std::ostream&ouf, const std::array<T, n>&arr) {
	ouf << '[';
	for (const auto&t : arr)	ouf << t << ", ";
	ouf << ']';
	return ouf;
}
//GraphSU, n,m
//at most p times, select k v, turn youdaozitu into its fantu.
//zuidahua m
//lmt: xianbaogaoguangguizaishuchu
//1-2-3 4	4 2 2 20
//n<=500, p almost fixed
//k and independence
//1 2 3 4
//if fix p eq inf, 2 turns can a->(k-1), b->(k-1)
//bianhuan P satisfies jiaohuanlv and jiehelv.
//thus we can tanxin or dp?
//6 1 3 20		1-2 3 4 5 6
//xianxingfangchengzu?
//n^3 accepted.
//n^2-n var, 
//t->k-t
//t->i + k-t+i=2i+k-t
//solve k=3: a-b-c-d-e-f -> 
//k -> (2,k-1) erfentu
#include "starmap.h"
constexpr u32 N = 502;
using G = std::array<std::array<u32, N>, N>;
using Step = std::array<u32, N>;
using Ans = std::vector<Step>;
clock_t cl;
u32 ti, tn;
void init(int c, int t) {
	cl = clock(), ti = 0, tn = t;
}
std::mt19937 mt(0x3C17);
void starmap(int n, int m, int k, int p, std::vector<int> u,
	std::vector<int> v) {
	G g{};
	for (int i = 0; i < m; ++i)
		g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
	DBG_IMPL(g);
	//n, k, p, g
	Ans ans;
	std::vector<u32> per(n);
	std::iota(per.begin(), per.end(), 1);
	clock_t limit = cl + 6 * CLOCKS_PER_SEC * (ti + 0.3) / tn;
	while (k > 2 && clock() < limit) {
		std::shuffle(per.begin(), per.end(), mt);
		int w = 0;
		int x = per[0], y = per[1];
		for (int i = 2; i <= k; ++i) {
			g[x][per[i]] ? --w : w++;
			g[y][per[i]] ? --w : w++;
		}
		if (w > 0 || mt() < 0xFFFFFFFF / 1919810) {
			Step s1, s2;
			s1[0] = x;
			for (int i = 2; i <= k; ++i)	s1[i - 1] = per[i];
			s2[0] = y;
			for (int i = 2; i <= k; ++i)	s2[i - 1] = per[i];
			ans.push_back(s1), ans.push_back(s2);
			DBG_IMPL(s1, s2);
			for (int i = 2; i <= k; ++i) {
				g[x][per[i]] ^= 1, g[per[i]][x] ^= 1;
				g[y][per[i]] ^= 1, g[per[i]][y] ^= 1;
			}
		}
	}
	limit = cl + 6 * CLOCKS_PER_SEC * (ti + 0.7) / tn;
	while (clock() < limit) {
		std::shuffle(per.begin(), per.end(), mt);
		int w = 0;
		for (int i = 0; i < k; ++i) {
			for (int j = i + 1; j < k; ++j) {
				g[per[i]][per[j]] ? --w : w++;
			}
		}
		if (w > 0 || mt() < 0xFFFFFFFF / 3919810) {
			Step s;
			for (int i = 0; i < k; ++i)	s[i] = per[i];
			ans.push_back(s);
			for (int i = 0; i < k; ++i) {
				for (int j = i + 1; j < k; ++j) {
					g[per[i]][per[j]] ^= 1, g[per[j]][per[i]] ^= 1;
				}
			}
			DBG_IMPL(per, g);
		}
	}
	m = 0;
	for (int i = 0; i <= n; ++i) {
		for (int j = i + 1; j <= n; ++j) {
			if (g[i][j])	++m;
		}
	}
	DBG_IMPL(g, m);
	report(m);
	std::map<u32, u32> vis;
	for (auto&s : ans) {
		std::sort(s.begin(), s.begin() + k);
		u32 h = 0;
		for (int i = 0; i < k; ++i)	h = h * 22695477 + s[i];
		vis[h]++;
	}
	for (const auto&s : ans) {
		u32 h = 0;
		for (int i = 0; i < k; ++i)	h = h * 22695477 + s[i];
		if ((vis[h] & 1) == 0)	continue;
		vis[h] = 0;
		std::vector<int> t(k);
		for (int i = 0; i < k; ++i)	t[i] = s[i];
		DBG_IMPL(t);
		invert(t);
	}
	ti++;
}
