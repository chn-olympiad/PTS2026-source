// Go in my style.
// Not afraid to dark.

#include <bits/stdc++.h>
using namespace std;

#define inline __inline__ __attribute__ ((always_inline))

namespace io {
	int pos;
	inline int read(int &p = pos) {
		static int v; static char c;
		p = 0, v = 1, c = getchar();
		while (!isdigit(c)) {
			if (c == '-') v = -1;
			c = getchar();
		}
		while (isdigit(c)) {
			p = (p << 1) + (p << 3) + (c - 48);
			c = getchar();
		}
		return p = v == 1 ? p : -p;
	}
	inline void write(int x) {
		static int sta[65], top;
		top = 0;
		if (x < 0) putchar('-'), x = -x;
		do {
			sta[++top] = x % 10;
			x /= 10;
		} while (x);
		while (top) putchar(sta[top--] + 48);
	}
	inline int next_blank() {
		static char c; c = getchar();
		while (!isdigit(c)) c = getchar();
		return c - '0';
	}
}

const int N = 200, M = 3000;
int n, m, s[N + 5], t[N + 5];

inline bool Check(int len) {
	if (len < n) return false;
	bool tag = false;
	for (int i = 1; i + n - 1 <= len; ++i) {
		bool flg = true;
		for (int j = 0; j < n; ++j)
			if (s[j + 1] != t[i + j])
				flg = false;
		if (flg) tag = true;
	}
	if (!tag) return false;
	s[n + 1] = -1;
	int res = 0;
	for (int i = 1; i <= len; ++i) {
		bool flg = false;
		for (int j = 0; i + j <= len; ++j) {
			if (!flg && s[j + 1] < t[i + j]) break;
			if (s[j + 1] > t[i + j]) flg = true;
			if (flg || j < n - 1) {
				++res;
//				if (len == 2 && t[1] == 1 && t[2] == 0) {
//					printf("%d %d\n", i, j);
//				}
			}
		}
	}
//	if (len == 2 && t[1] == 1 && t[2] == 0) printf("<%d>\n", res);
	return res == m;
}

inline void ARKNIGHTS() {
	io::read(n), io::read(m);
	for (int i = 1; i <= n; ++i) s[i] = io::next_blank();
	if (n <= 15 && m <= 200) {
		for (int len = 1; len <= 15; ++len)
			for (int i = 0; i < (1 << len); ++i) {
				for (int j = 1; j <= len; ++j) t[j] = i >> (j - 1) & 1;
				if (Check(len)) {
					for (int j = 1; j <= len; ++j) printf("%d", t[j]);
					puts("");
					return ;
				}
			}
		puts("Impossible");
		return ;
	}
}

signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	io::read();
	for (int T = io::read(); T--; ARKNIGHTS()) ;
	
	return 0;
}