// grader.cpp (Federico-Prask customized)
#include <bits/stdc++.h>
#include "perm.h"

#define file(s) \
	freopen(#s".in", "r", stdin), freopen(#s".out", "w", stdout)

namespace grader {
	int n, m;
	std::vector<int> p;
	int ask(std::vector<int> w) {
		std::vector<int> s(n);
		for (int x: w) s[x] = 1;
		for (int i = 0; i < n; i++)
			if (!s[i])
				return i;
		return n;
	}
	int query(int l, int r) {
		if (l < 0 or r > n - 1 or l > r) {
			// std::cout << "Invalid operation." << std::endl;
			printf("Invalid operation.\n");
			exit(0);
		}
		m++;
		return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
	}
}
int query (int l, int r) {
	return grader::query(l, r);
}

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

signed main() {
	#ifndef DEBUG
	file(perm);
	#endif
	int c, t, m = 0;
	// std::cin >> c >> t;
	c = read(), t = read();
	init(c, t);
	for (int i = 1; i <= t; i++) {
		int n;
		// std::cin >> n;
		n = read();
		std::vector<int> p(n);
		// for (int j = 0; j < n; j++) std::cin >> p[j];
		for (int j = 0; j < n; j++) p[j] = read();
		grader::n = n;
		grader::m = 0;
		grader::p = p;
		auto q = perm(n);
		if (static_cast<int>(q.size()) != n) {
			// std::cout << "Invalid operation." << std::endl;
			printf("Invalid operation in Case %d.\n", i);
			return 0;
		}
		std::vector<int> f(n);
		for (int j = 0; j < n; j++) {
			if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
				// std::cout << "Wrong answer." << std::endl;
				printf("WA-Type-A:Wrong answer in Case %d, error occured while the giving array has a wrong number range or it has repeat elements. Error occurs on q[%d].\n", i, j);
			}
			f[q[j]] = 1;
		}
		for (int l = 0; l < n; l++)
			for (int r = l + 1; r < n; r++) {
				// 暴力探查每一个区间
				int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
				int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
				if (resp != resq) {
					// std::cout << "Wrong answer." << std::endl;
					printf("WA-Type-B:Wrong answer in Case %d, error occured in segment [%d, %d].\nYour Array:", i, l, r);
					for(int j = 0; j < n; j++) {
						if (j == l) {
							printf(" [ ");
						}
						printf("%d ", q[j]);
						if (j == r) {
							printf(" ] ");
						}
					}
					printf("\nThe Original Array:");
					for(int j = 0; j < n; j++) {
						if (j == l) {
							printf(" [ ");
						}
						printf("%d ", p[j]);
						if (j == r) {
							printf(" ] ");
						}
					}
					printf("\n");
					printf("mex(P[l, r]) = %d, ", resp);
					printf("mex(Q[l, r]) = %d\n", resq);
					return 0;
				}
			}
		m = std::max(m, grader::m);
	}
	// std::cout << "Correct.\n" << m << std::endl;
	printf("Correct! You got an AC here.\n%d\n", m);
	return 0;
}