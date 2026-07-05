//GZ-015 遵义市第四中学 蒋晨阳
#include <bits/stdc++.h>
using i8 = signed char;
using u8 = unsigned char;
using i16 = short;
using u16 = unsigned short;
using i32 = int;
using u32 = unsigned;
#define a2pow32(x)	(31 - __builtin_clz(x))
using i64 = long long;
using u64 = unsigned long long;
#ifdef CTL_LOCAL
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
	std::cerr << "$ line:\n",	\
	dbgImpl(#__VA_ARGS__, __VA_ARGS__),	\
	std::cerr << '\n')
#else
#define DBG(...)	(void)0
void dbgImpl(...) {}
#define DBG_IMPL(...)	(void)0
#endif

#include "perm.h"
//array len 3e4, 6e5 chance to get mex of a range
//output an array with all ranges' mex as same.
//4 2 3 5 0 1
//4         1	query for range excluding info wastes.
//4       0 1	attention, O(log n).
//4       0 1	what "wastes" just be accepted.
//you will never know where 5 was unless by excluding.
//4 2     0 1	exclude: 3, 5
//WHAT IS EXCLUDE?
//a (x y) b		a,b < x,y
//then, does zero matters?
//we just need to know suffix and(or) prefix.
//1 4 2 8 5 7 0 3 6
//1               6
//1             3 6	exc: >3
//1           0 3 6	exc: >1
//submit
//0 1 2 3 4 5 6 7
//0             7	exc: none
//0           6 6
//submit
//0 2 4 6 1 3 5 7
//0       1 3 5 7
//submit
//3 4 1 0 2 6 7 5
//3         * * 5	exc: >5
//3 *     2 * * 5	exc: >3
//expand the range and find the mex ge target.
//thus, mex are limited including smaller.
void init(int c, int t) {
	(void)c, (void)t;
    return;
}
std::vector<int> perm(int n) {
	DBG(clock_t c = clock());
	//state
	std::vector<int> ans(n, -1);
	std::vector<int> cnt(n, -1);
	//n shall > 1
	int x = 0, y = n - 1, excx, excy, exc, rprog = n;
	ans[x] = query(x + 1, y), cnt[ans[x]] = x;
	ans[y] = query(x, y - 1), cnt[ans[y]] = y;
	excx = ans[x], excy = ans[y], exc = std::max(excx, excy);
	while (rprog && cnt[rprog - 1] != -1)	--rprog;
	while (y >= x + 2) {
		//DBG_IMPL(x, y, excx, excy, exc, rprog);
		if (ans[x] > ans[y]) {
			++x;
			ans[x] = query(x + 1, y);
			if (ans[x] >= exc)	ans[x] = --rprog;
			cnt[ans[x]] = x;
			while (rprog && cnt[rprog - 1] != -1)	--rprog;
		} else {
			--y;
			ans[y] = query(x, y - 1);
			if (ans[y] >= exc)	ans[y] = --rprog;
			cnt[ans[y]] = y;
			while (rprog && cnt[rprog - 1] != -1)	--rprog;
		}
		excx = std::min(excx, ans[x]), excy = std::min(excy, ans[y]);
		exc = std::max(excx, excy);
	}
	DBG(std::cerr << (clock() - c) << '\n');
	return ans;
}
