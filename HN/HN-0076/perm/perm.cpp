// rp++
#include <bits/stdc++.h>
#include "perm.h"

void init(int c, int t) {
	return ;
}

std::vector<int> perm(int n) {
	// printf("Running perm()\n");
	bool vis[30005];
	memset(vis, 0, sizeof(vis));
	int pos0 = -1;
	std::vector <int> q(n, -1);
	int l = query(1, n - 1), r = query(0, n - 2);
	q[0] = l, q[n - 1] = r;
	// printf("Filled %d on %d.\n", l, 0);
	// printf("Filled %d on %d.\n", r, n - 1);
	vis[l] = true, vis[r] = true;
	int res;
	for (int i = 0; i < n - 1; i++) {
		res = query(0, i);
		// printf("Result: %d.\n", res);
		if (res > 0) {
			pos0 = i;
			break;
		}
	}
	// __nxt: ;
	q[pos0] = 0;
	// printf("Filled %d on %d.\n", 0, pos0);
	vis[0] = true;
	// 其实这玩意并没有用
	int dir = 0;
	l = pos0, r = pos0;
	int lastres = res;
	res = query(l, r);
	// printf("Query[%d, %d], Result: %d, Last Result: %d.\n", l, r, res, lastres);
	if (res == 1) {
		// 向右搜！（1 在右区间）
		dir = 1;
		while (r <= n - 1) {
			// printf("AR, r = %d.\n", r);
			// 看看能不能更新？
			res = query(l, r);
			// printf("Query[%d, %d], Result: %d, Last Result: %d.\n", l, r, res, lastres);
			// 不能
			if (res == lastres) {
				// printf("AR-C1\n");
				r++;
				continue;
			} else { // 能！
				// printf("AR-C2\n");
				q[r] = lastres;
				// printf("Filled %d on %d.\n", lastres, r);
				vis[lastres] = true;
				// 前面的空隙能补吗？
				if (res > lastres + 1) {
					// printf("AR-C2-1\n");
					for (int j = l; j <= r && res > lastres; j++) {
						if (q[j] == -1) {
							// 补！（但是注意有没有用过的问题）
							while (vis[++lastres] && res > lastres);
							if (res > lastres && vis[lastres] == false) {
								q[j] = lastres;
								// printf("Filled %d on %d.\n", lastres, j);
								vis[lastres] = true;
							}
							// 没有分讨关于这个区间还是少了的问题
						}
					}
				}
				// printf("AR-3\n");
			}
			lastres = res;
			r++;
		}
		r--;
		// 搜不动了，向左搜！
		dir = -1;
		// 同理！
		while (l >= 0) {
			// printf("AL, l = %d.\n", l);
			res = query(l, r);
			// printf("Query[%d, %d], Result: %d, Last Result: %d.\n", l, r, res, lastres);
			if (res == lastres) {
				// printf("AL-C1\n");
				l--;
				continue;
			} else {
				// printf("AL-C2\n");
				// 这里记得改一下
				q[l] = lastres;
				// printf("Filled %d on %d.\n", lastres, l);
				vis[lastres] = true;
				if (res > lastres + 1) {
					// printf("AL-C2-1\n");
					// 为什么不是 pos0？ -> 因为可能也有右边区间造成的升位，而且还是能确定的。
					for (int j = l; j <= r && res > lastres; j++) {
						if (q[j] == -1) {
							while (vis[++lastres] && res > lastres);
							if (res > lastres && vis[lastres] == false) {
								q[j] = lastres;
								// printf("Filled %d on %d.\n", lastres, j);
								vis[lastres] = true;
							}
						}
					}
				}
				// printf("AL-3\n");
			}
			lastres = res;
			l--;
		}
		l++;
	} else {
		// 向左搜！（1 在左区间）
		dir = -1;
		while (l >= 0) {
			// printf("BL, l = %d.\n", l);
			res = query(l, r);
			// printf("Query[%d, %d], Result: %d, Last Result: %d.\n", l, r, res, lastres);
			if (res == lastres) {
				// printf("BL-C1\n");
				l--;
				continue;
			} else {
				// printf("BL-C2\n");
				q[l] = lastres;
				// printf("Filled %d on %d.\n", lastres, l);
				vis[lastres] = true;
				if (res > lastres + 1) {
					// printf("BL-C2-1\n");
					// 为什么不是 pos0？ -> 因为可能也有右边区间造成的升位，而且还是能确定的。
					for (int j = l; j <= r && res > lastres; j++) {
						if (q[j] == -1) {
							while (vis[++lastres] && res > lastres);
							if (res > lastres && vis[lastres] == false) {
								q[j] = lastres;
								// printf("Filled %d on %d.\n", lastres, j);
								vis[lastres] = true;
							}
						}
					}
				}
				// printf("BL-3\n");
			}
			lastres = res;
			l--;
		}
		l++;
		// 搜不动了，向右搜！
		dir = 1;
		while (r <= n - 1) {
			// printf("BR, r = %d.\n", r);
			// 看看能不能更新？
			res = query(l, r);
			// printf("Query[%d, %d], Result: %d, Last Result: %d.\n", l, r, res, lastres);
			// 不能
			if (res == lastres) {
				// printf("BR-C1\n");
				r++;
				continue;
			} else { // 能！
				// printf("BR-C2\n");
				q[r] = lastres;
				// printf("Filled %d on %d.\n", lastres, r);
				vis[lastres] = true;
				// 前面的空隙能补吗？
				if (res > lastres + 1) {
					// printf("BR-C2-1\n");
					for (int j = l; j <= r && res > lastres; j++) {
						if (q[j] == -1) {
							// 补！（但是注意有没有用过的问题）
							while (vis[++lastres] && res > lastres);
							if (res > lastres && vis[lastres] == false) {
								q[j] = lastres;
								// printf("Filled %d on %d.\n", lastres, j);
								vis[lastres] = true;
							}
						}
					}
				}
				// printf("BR-3\n");
			}
			lastres = res;
			r++;
		}
		r--;
	}
	// printf("END-1\n");
	int j = 0;
	// 补上无法确认的空位
	for (int i = 0; i <= n - 1; i++) {
		// printf("END-LOOP\n");
		if (q[i] == -1) {
			while (vis[j]) j++;
			q[i] = j;
			// printf("Filled %d on %d.\n", j, i);
			vis[j] = true;
		}
	}
	// printf("END\n");
	// printf("Completely Running perm().\n\n");
	return q;
}
/*
8:30 看到题 内心 OS：nb，T1 是听学长说过的原题，没做所以不会做
我去了

10:08 样例2 WA on Case 1。

11:55 确认了 Subtask3&4 能过，但分数估计只有 15pts

魔改后的grader.cpp:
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

*/