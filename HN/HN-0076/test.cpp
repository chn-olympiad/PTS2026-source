// rp++
#include <bits/stdc++.h>

#define file (s)\
	freopen(#s".in", "r", stdin), freopen(#s".out", "w", stdout)

using i64 = long long;
using ull = unsigned long long;
using i28 = __int128;

inline int read() {
	register char ch = getchar_unlocked();
	register int x = 0, sgn = 1;
	for (; !isdigit(ch); ch = getchar_unlocked()) {
		if (ch == '-') {
			sgn = -1;
		}
		if (ch == EOF) {
			return -1;
		}
	}
	for (; isdigit(ch); ch = getchar_unlocked()) {
		x *= 10;
		x += ch - '0';
	}
	return x * sgn;
}

inline void work() {

}

int main() {
	#ifndef DEBUG
	file(test);
	#endif

	work();

	return 0;
}