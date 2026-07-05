/*
🌑🌒🌓🌔🌕🌖🌗🌘
祝所有人
🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑
🌑🌑🌒🌕🌕🌕🌕🌖🌑🌑🌑🌑🌔🌕🌕🌕🌖🌑🌑🌑🌑🌒🌕🌕🌕🌕🌖🌑🌑🌑🌑🌔🌕🌕🌕🌖🌑🌑🌑
🌑🌒🌕🌕🌕🌕🌕🌕🌖🌑🌑🌔🌕🌕🌕🌕🌕🌖🌑🌑🌒🌕🌕🌕🌕🌕🌕🌖🌑🌑🌔🌕🌕🌕🌕🌕🌖🌑🌑
🌑🌔🌕🌖🌑🌑🌑🌕🌕🌑🌔🌕🌕🌖🌑🌔🌕🌕🌖🌑🌔🌕🌖🌑🌑🌑🌕🌕🌑🌔🌕🌖🌑🌑🌑🌔🌕🌖🌑
🌑🌑🌑🌑🌑🌑🌑🌕🌕🌑🌔🌕🌖🌑🌑🌑🌔🌕🌖🌑🌑🌑🌑🌑🌑🌑🌕🌕🌑🌔🌕🌖🌑🌑🌑🌑🌑🌑🌑
🌑🌑🌑🌑🌑🌑🌑🌕🌕🌑🌔🌕🌖🌑🌑🌑🌔🌕🌖🌑🌑🌑🌑🌑🌑🌑🌕🌕🌑🌔🌕🌕🌕🌕🌕🌕🌖🌑🌑
🌑🌑🌑🌑🌕🌕🌕🌕🌕🌑🌔🌕🌖🌑🌑🌑🌔🌕🌖🌑🌑🌑🌑🌕🌕🌕🌕🌕🌑🌔🌕🌕🌕🌕🌕🌕🌕🌖🌑 RP++!!
🌑🌑🌔🌕🌕🌕🌕🌕🌑🌑🌔🌕🌖🌑🌑🌑🌔🌕🌖🌑🌑🌔🌕🌕🌕🌕🌕🌑🌑🌔🌕🌖🌑🌑🌑🌔🌕🌖🌑
🌑🌔🌕🌕🌕🌕🌑🌑🌑🌑🌔🌕🌖🌑🌑🌑🌔🌕🌖🌑🌔🌕🌕🌕🌕🌑🌑🌑🌑🌔🌕🌖🌑🌑🌑🌔🌕🌖🌑
🌑🌔🌕🌖🌑🌑🌑🌑🌑🌑🌔🌕🌕🌖🌑🌔🌕🌕🌖🌑🌔🌕🌖🌑🌑🌑🌑🌑🌑🌔🌕🌖🌑🌑🌑🌔🌕🌖🌑
🌑🌔🌕🌕🌕🌕🌕🌕🌕🌑🌑🌔🌕🌕🌕🌕🌕🌖🌑🌑🌔🌕🌕🌕🌕🌕🌕🌕🌑🌑🌔🌕🌕🌕🌕🌕🌖🌑🌑
🌑🌔🌕🌕🌕🌕🌕🌕🌕🌑🌑🌑🌔🌕🌕🌕🌖🌑🌑🌑🌔🌕🌕🌕🌕🌕🌕🌕🌑🌑🌑🌔🌕🌕🌕🌖🌑🌑🌑
🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑🌑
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

inline std::string readstr() {
	register std::string str;
	register char ch = getchar_unlocked();
	for (; !isalnum(ch); ch = getchar_unlocked()) {
		if (ch == EOF) {
			return str;
		}
	}
	for (; isalnum(ch); ch = getchar_unlocked()) {
		str += ch;
	}
	return str;
}

void work() {
	int n = read(), k = read();
	std::string s = readstr();
	char c;
	if (s[0] == '0') {
		c = '0';
	} else {
		c = '1';	
	}
	int sz = s.size();
	int cnt = (sz + 2) * (sz - 1) / 2;
	int gs = sz;
	while (cnt < k) {
		cnt += sz - 1;
		gs++;
	}
	if (cnt > k) {
		printf("Impossible\n");
	} else {
		for (int i = 1; i <= gs; i++) {
			printf("%c", c);
		}
		printf("\n");
	}
	return ;
}

int main() {
	//file(string);
	int c = read(), t = read();
	while(t--) {
		work();
	}
	return 0;
}

/*
12:12 😨hungry.jpg
12:38 发现特殊性质伪了
*/