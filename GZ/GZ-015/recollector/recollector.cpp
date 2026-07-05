//GZ-015	遵义市第四中学	蒋晨阳
#include <bits/stdc++.h>
using i8 = signed char;
using u8 = unsigned char;
using i16 = short;
using u16 = unsigned short;
using i32 = int;
using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;
#define a2pow32(x)	(31 - __builtin_clz(x))
constexpr u64 mod = 998244353;
struct M {
	u64 p, cnt, ans;	//p, cntofnode, eofedge
};
using VM = std::vector<M>;
//debug
std::ostream&operator<<(std::ostream&ouf, const M&t) {
	ouf << t.p <<", " << t.cnt << ", " << t.ans;
	return ouf;
}
template <class T>
std::ostream&operator<<(std::ostream&ouf, const std::vector<T>&arr) {
	ouf << '[';
	for (const auto&m : arr)	ouf << m << "; ";
	ouf << ']';
	return ouf;
}
void checkVM(const VM&arr) {
	u64 sp = 0, cnt = 0;
	for (const auto&t : arr) {
		sp = (sp + t.p) % mod;
		assert(!t.p || !cnt || cnt == t.cnt);
		if (t.p)	cnt = t.cnt;
	}
	assert(sp == 1);
}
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
#else
#define DBG(...)	(void)0
void dbgImpl(...) {}
#endif
#define DBG_IMPL(comment, ...) \
	DBG(std::cerr << "$ " << #comment << '\n',	\
		dbgImpl(#__VA_ARGS__, ##__VA_ARGS__))
//debug_end
u64 powi(u64 a, u64 b) {
	u64 c = 1;
	while (b) {
		if (b & 1)	c = a * c % mod;
		a = a * a % mod, b >>= 1;
	}
	return c;
}
u64 inv(u64 x) {
	return powi(x, mod - 2);
}
M operator*(const M&a, const M&b) {
	u64 p, cnt, ans;
	p = a.p * b.p % mod;
	cnt = a.cnt + b.cnt;
	ans = (a.ans + b.ans) % mod;
	//DBG_IMPL(M*, a, b, M{p, cnt, ans});
	return {p, cnt, ans};
}
M operator+(const M&a, const M&b) {
	u64 p, cnt, ans;
	p = (a.p + b.p) % mod;
	cnt = std::max(a.cnt, b.cnt);
	ans = (a.p * a.ans + b.p * b.ans) % mod * inv(a.p + b.p) % mod;
	//DBG_IMPL(M+, a, b, M{p, cnt, ans});
	return {p, cnt, ans};
}
M add(const M&a, u32 al, const M&b, u32 bl) {
	u64 p, cnt, ans;
	p = a.p * b.p % mod * al % mod * inv(al + bl) % mod;
	cnt = a.cnt + b.cnt + 1;
	ans = (a.ans + b.ans + b.cnt);
	//DBG_IMPL(M add, a, al, b, bl, M{p, cnt, ans});
	return {p, cnt, ans};
}
VM operator*(const VM&a, const VM&b) {
	if (a.empty() && b.empty())	return {};
	VM ret(a.size() + b.size() - 1);
	for (u32 i = 0; i < a.size(); ++i) {
		for (u32 j = 0; j < b.size(); ++j) {
			ret[i + j] = ret[i + j] + a[i] * b[j];
		}
	}
	//DBG_IMPL(VM*, a, b, ret);
	return ret;
}
VM operator+(const VM&a, const VM&b) {
	VM ret(std::max(a.size(), b.size()));
	for (u32 i = 0; i < a.size(); ++i)
		ret[i] = ret[i] + a[i];
	for (u32 j = 0; j < b.size(); ++j)
		ret[j] = ret[j] + b[j];
	//DBG_IMPL(VM+, a, b, ret);
	return ret;
}
VM operator<<(const VM&a, const VM&b) {
	VM ret(a.size() + 1);
	for (u32 i = 0; i < a.size(); ++i) {
		for (u32 j = 0; j < b.size(); ++j) {
			ret[i + 1] = ret[i + 1] + add(a[i], i, b[j], j);
		}
	}
	//DBG_IMPL(VM<<, a, b, ret);
	return ret;
}
struct G {
	using E = std::tuple<u32, u32>;
	std::vector<u32> h;
	std::vector<E> b;
	G(u32 n, u32 m = 0) : h(n) {
		if (m)	b.reserve(m * 2 + 1);
		b.push_back({});
	}
	void aue(u32 u, u32 v) {
		b.push_back({h[u], v}), h[u] = b.size() - 1;
		b.push_back({h[v], u}), h[v] = b.size() - 1;
	}
	VM dfs(u32 u, u32 par) {
		VM ret;
		std::vector<VM> arr;
		for (u32 p = h[u], v; p; ) {
			std::tie(p, v) = b[p];
			if (v == par)	continue;
			arr.push_back(dfs(v, u));
		}
		for (u32 i = 0; i < arr.size(); ++i) {
			VM big = arr[i];
			VM small = {{1, 0, 0}};
			for (u32 j = 0; j < arr.size(); ++j) {
				if (i == j)	continue;
				small = small * arr[j];
			}
			//DBG_IMPL(dfs1, big, small, big << small);
			ret = ret + (big << small);
		}
		if (ret.empty()) {
			ret.push_back({0, 0, 0});
			ret.push_back({1, 1, 0});
		}
		//DBG_IMPL(dfs_final, u, par, ret);
		DBG(checkVM(ret));
		return ret;
	}
};
std::ostream&operator<<(std::ostream&ouf, VM&&a) {
	u64 ans = 0;
	for (u32 i = 0; i < a.size(); ++i) {
		ans = (ans + a[i].p * a[i].ans % mod) % mod;
	}
	ouf << ans;
	return ouf;
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	std::cin.tie(0)->sync_with_stdio(0);
	u32 c, t;
	std::cin >> c >> t;
	while (t--) {
		u32 n;
		std::cin >> n;
		G g(n, n - 1);
		for (u32 i = 0; i < n - 1; ++i) {
			u32 u, v;
			std::cin >> u >> v, g.aue(u - 1, v - 1);
		}
		std::cout << std::move(g.dfs(0, 0)) << '\n';
	}
}
