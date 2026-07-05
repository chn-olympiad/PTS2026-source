// rp++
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

void work() {

	return ;
}

int main() {
	work();
	return 0;
}