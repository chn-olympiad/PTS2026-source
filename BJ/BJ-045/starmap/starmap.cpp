#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
	return;
}
vector<tuple<int, int, int> > ops;
vector<tuple<int, int, int, int> > ops4;
bool a[505][505];
void flip3(int x, int y, int z) {
	int minn = min(min(x, y), z), maxn = max(max(x, y), z);
	y = x + y + z - minn - maxn;
	x = minn;
	z = maxn;
	a[x][y] ^= 1;
	a[x][z] ^= 1;
	a[y][z] ^= 1;
	ops.push_back({x, y, z});
}
void flip4(int x, int y, int z, int w) {
	// cout << "flip4 " << x << ' ' << y << ' ' << z << ' ' << w << endl;
	a[min(x, y)][max(x, y)] ^= 1;
	a[min(y, z)][max(y, z)] ^= 1;
	a[min(z, w)][max(z, w)] ^= 1;
	a[min(w, x)][max(w, x)] ^= 1;
	ops4.push_back({x, y, z, w});
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	memset(a, 0, sizeof(a));
	ops.clear();
	ops4.clear();
	for (int i = 0; i < m; i++) {
		a[min(u[i], v[i])][max(u[i], v[i])] = 1;
	}
	if (k == 2) {
		report(n * (n - 1) / 2);
		// cout << "k=2" << endl;
		for (int i = 1; i <= n; i++) {
			for (int j = i + 1; j <= n; j++) {
				if (!a[i][j]) {
					// cout << i << ' ' << j << endl;
					invert({i, j});
				}
			}
		}
		return;
	} // else if (k == 3) {
		for (int i = 1; i <= n; i++) {
			for (int j = i + 1; j < n; j++) {
				if (!a[i][j]) {
					flip3(i, j, n);
				}
			}
		}
		vector<int> not_connected_with_n;
		for (int i = 1; i < n; i++) {
			if (!a[i][n]) {
				not_connected_with_n.push_back(i);
			}
		}
		while (not_connected_with_n.size() >= 2) {
			int x = not_connected_with_n.back();
			not_connected_with_n.pop_back();
			flip3(not_connected_with_n.back(), x, n);
			not_connected_with_n.pop_back();
		}
		int cnt = 0;
		for (int i = 1; i <= n; i++) {
			for (int j = i + 1; j <= n; j++) {
				cnt += a[i][j];
			}
		}
		report(cnt);
		if (ops.size() * (k == 3 ? 1 : 3) > p) {
			return;
		}
		for (tuple<int, int, int> I : ops) {
			int x = get<0>(I), y = get<1>(I), z = get<2>(I);
			// cout << "flip3 " << x << ' ' << y << ' ' << z << endl;
			if (k == 3) {
				invert({x, y, z});
			} else {
				vector<int> op;
				for (int i = 1; i <= n; i++) {
					if (i != x && i != y && i != z) {
						op.push_back(i);
					}
				}
				op.resize(k - 2);
				op.push_back(x);
				op.push_back(y);
				invert(op);
				op.back() = z;
				invert(op);
				op.rbegin()[1] = y;
				invert(op);
			}
		}
		return;
	/*
	}
	// cout << __LINE__ << endl;
	for (int i = 1; i <= n; i++) {
		vector<int> not_connected_with_i;
		for (int j = i + 1; j <= n - 2; j++) {
			if (!a[i][j]) {
				not_connected_with_i.push_back(j);
			}
		}
		while (not_connected_with_i.size() >= 2) {
			int x = not_connected_with_i.back();
			not_connected_with_i.pop_back();
			flip4(i, not_connected_with_i.back(), n, x);
			not_connected_with_i.pop_back();
		}
		if (!not_connected_with_i.empty()) {
			flip4(i, not_connected_with_i[0], n - 1, n);
		}
	}
	// cout << __LINE__ << endl;
	FITTING_LAST_TWO:;
	vector<int> c1, c2, c12;
	for (int i = 1; i <= n - 2; i++) {
		if (!a[i][n - 1] && !a[i][n]) {
			c12.push_back(i);
		} else if (!a[i][n - 1]) {
			c1.push_back(i);
		} else if (!a[i][n]) {
			c2.push_back(i);
		}
	}
	// cout << __LINE__ << endl;
	while (c12.size() >= 2) {
		int x = c12.back();
		c12.pop_back();
		flip4(n, x, n - 1, c12.back());
		c12.pop_back();
	}
	// cout << __LINE__ << endl;
	if (!c12.empty()) {
		int x = -1;
		if (!c1.empty()) {
			x = c1.back();
			c1.pop_back();
		} else if (!c2.empty()) {
			x = c2.back();
			c2.pop_back();
		}
		if (x != -1) {
			flip4(n, c12[0], n - 1, x);
			goto FITTING_LAST_TWO;
		}
	}
	// cout << __LINE__ << endl;
	while (!c1.empty() && !c2.empty()) {
		flip4(n, c1.back(), n - 1, c2.back());
		c1.pop_back();
		c2.pop_back();
	}
	int cnt = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = i + 1; j <= n; j++) {
			cnt += a[i][j];
		}
	}
	report(cnt);
	if (ops4.size() * 4 > p) {
		return;
	}
	// cout << __LINE__ << endl;
	for (tuple<int, int, int, int> I : ops4) {
		int x = get<0>(I), y = get<1>(I), z = get<2>(I), w = get<3>(I);
		vector<int> op;
		for (int i = 1; i <= n; i++) {
			if (i != x && i != y && i != z && i != w) {
				op.push_back(i);
			}
		}
		op.resize(k - 2);
		op.push_back(x); op.push_back(y); invert(op); op.pop_back(); op.pop_back();
		op.push_back(y); op.push_back(z); invert(op); op.pop_back(); op.pop_back();
		op.push_back(z); op.push_back(w); invert(op); op.pop_back(); op.pop_back();
		op.push_back(w); op.push_back(x); invert(op); op.pop_back(); op.pop_back();
	}
	// cout << __LINE__ << endl;
	*/
}

/*

交互；伪交互的传统；大 DS

0:25 想出 T1，有趣
1:10 写完，过样例
1:20 拍出一个 corner，修了
1:30 大概过拍了
1:50 想出 k=3 做法，不会证，大概是 40pts，正确性不会证，但是感觉很对，有可能能获得额外分数的 25%？要是这个 55 分能拿到再在 T3 打个暴力就可以光荣下播
2:40 很好写，写完，好像只能通过 k=3 的。好像假完了。
3:25 想出一个可以 flip 四元环的方法，不会证，大概是对的。
3:50 假了。

grader:

#include <bits/stdc++.h>
#include "starmap.h"

namespace grader {
    int n, k, p, m, c;
    struct Bitset {
        std::vector<uint64_t> b;
        Bitset(int n) {b.resize((n + 63) >> 6);}
        void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
        void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
        int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
        void operator^=(const Bitset &B) {
            for (size_t i = 0; i < b.size(); i++)
                b[i] ^= B.b[i];
        }
        int count() {
            int r = 0;
            for (size_t i = 0; i < b.size(); i++)
                r += __builtin_popcountll(b[i]);
            return r;
        }
    };
    std::vector<Bitset> B;
    void ensure(bool expr, int type) {
        if (!expr) {
            std::cout << "Invalid operation. " << type << std::endl;
            exit(0);
        }
    }
    void init() {
        m = 0;
        c = -1;
        B.assign(n, n);
    }
    void add(int u, int v) {
        B[--u].set(--v);
    }
    void report(int c) {
        ensure(grader::c == -1, 1);
        ensure(0 <= c and c <= n * (n - 1) / 2, 2);
        grader::c = c;
    }
    void invert(const std::vector<int> &s) {
        ensure(c != -1, 3);
        ensure(static_cast<int>(s.size()) == k, 4);
        ensure(m < p, 5);
        m++;
        Bitset F(n);
        for (int i = 0; i < k; i++) {
            ensure(1 <= s[i] and s[i] <= n and !F.ask(s[i] - 1), 6);
            F.set(s[i] - 1);
        }
        for (int i = 0; i < n; i++)
            if (F.ask(i)) {
                F.reset(i);
                B[i] ^= F;
            }
    }
    void output() {
        int r = 0;
        for (int i = 0; i < n; i++)
            r += B[i].count();
        std::cout << c << ' ' << (r == c) << std::endl;
    }
}
void report(int c) {
    grader::report(c);
}
void invert(std::vector<int> s) {
	// for (int i : s) std::cout << i << ' '; std::cout << std::endl;
    grader::invert(s);
}

signed main() {
    int c, t;
    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n, m, k, p;
        std::cin >> n >> m >> k >> p;
        grader::n = n;
        grader::k = k;
        grader::p = p;
        std::vector<int> u(m), v(m);
        grader::init();
        for (int j = 0; j < m; j++)
            std::cin >> u[j] >> v[j], grader::add(u[j], v[j]);
        starmap(n, m, k, p, u, v);
        grader::output();
    }
    return 0;
}

starmap.h

#ifndef STARMAP_H
#define STARMAP_H

#include <vector>

void init(int c, int t);
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v);
void report(int c);
void invert(std::vector<int> s);

#endif // STARMAP_H

*/
