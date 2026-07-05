// GZ-017 林钰涵 贵阳市第一实验中学
#include "perm.h"
#include <bits/stdc++.h>

int testid;
struct A {
	int l, r, id;
} a[30005];
std::vector<int> ans, l, r;
int v[120005];

void build(int p, int l, int r) {
	if (l == r) v[p] = 1;
	else {
		int mid = (l + r) / 2;
		build(p << 1, l, mid);
		build(p << 1 | 1, mid + 1, r);
		v[p] = v[p << 1] + v[p << 1 | 1];
	}
}

void modify(int p, int l, int r, int pos) {
	if (l == r) v[p] = 0;
	else {
		int mid = (l + r) / 2;
		if (pos <= mid) modify(p << 1, l, mid, pos);
		else modify(p << 1 | 1, mid + 1, r, pos);
		v[p] = v[p << 1] + v[p << 1 | 1];
	}
}

int query(int p, int l, int r, int ql, int qr) {
	if (l > qr || r < ql || ql > qr || !v[p]) return -1;
	if (l == r) return l;
	int mid = (l + r) / 2;
	int res = query(p << 1, l, mid, ql, qr);
	if (res == -1) res = query(p << 1 | 1, mid + 1, r, ql, qr);
	return res;
}

void init(int testid_, int testnum) {
	testid = testid_;
}

std::vector<int> perm(int n) {
	ans.assign(n, 0);
	if (testid == 9 || testid == 10) {
		std::queue<int> q;
		for (int i = 1, cur = 1; i < n; i++) {
			int qs = query(0, i);
			if (qs != cur) {
				ans[i] = cur;
				for (int j = qs - 1; j > cur; j--) {
					ans[q.front()] = j;
					q.pop();
				}
				cur = qs;
			} else q.push(i);
		}
		return ans;
	}
	if (testid == 11 || testid == 12) {
		int L = -1, R = n;
		while (L + 1 < R) {
			int mid = (L + R) / 2;
			if (query(0, mid)) R = mid;
			else L = mid;
		}
		L = R;
		int cur = 1;
		while (L > 0 && R + 1 < n) {
			if (query(L - 1, R) == cur + 1) ans[L - 1] = cur++, --L;
			else ans[R + 1] = cur++, ++R;
		}
		while (L > 0) {
			ans[L - 1] = cur++, --L;
		}
		while (R + 1 < n) {
			ans[R + 1] = cur++, ++R;
		}
		return ans;
	}
	int L = -1, R = n;
	while (L + 1 < R) {
		int mid = (L + R) / 2;
		if (query(0, mid)) R = mid;
		else L = mid;
	}
	L = R;
	int pos0 = R, cur = 1;
	l.assign(n, 0);
	r.assign(n, n - 1);
	l[0] = r[0] = pos0;
	while (L >= 0 && R < n && cur <= n) {
		int res = query(0, R);
		if (res > cur) {
			int LL = -1, RR = L;
			while (LL + 1 < RR) {
				int mid = (LL + RR) / 2;
				int c = query(mid, R);
				if (c <= cur) {
					RR = mid;
				} else {
					LL = mid, res = c;
				}
			}
			l[cur] = LL, r[cur] = LL;
			for (int i = cur + 1; i < res; i++) {
				l[i] = LL, r[i] = R;
			}
			L = LL, cur = res;
		} else {
			int LL = R, RR = n;
			while (LL + 1 < RR) {
				int mid = (LL + RR) / 2;
				int c = query(L, mid);
				if (c <= cur) {
					LL = mid;
				} else {
					RR = mid, res = c;
				}
			}
			l[cur] = RR, r[cur] = RR;
			for (int i = cur + 1; i < res; i++) {
				l[i] = L, r[i] = RR;
			}
			R = RR, cur = res;
		}
	}
	for (int i = 0; i < n; i++) {
		a[i] = A{l[i], r[i], i};
	}
	std::sort(a, a + n, [&](const A& l, const A& r) { return l.r < r.r || (l.r == r.r && l.l < r.l); });
	build(1, 0, n - 1);
	for (int i = 0; i < n; i++) {
		int pos = query(1, 0, n - 1, a[i].l, a[i].r);
		modify(1, 0, n - 1, pos);
		ans[pos] = a[i].id;
	}
	return ans;
}

//namespace grader {
//    int n, m;
//    std::vector<int> p;
//    int ask(std::vector<int> w) {
//        std::vector<int> s(n);
//        for (int x: w) s[x] = 1;
//        for (int i = 0; i < n; i++)
//            if (!s[i])
//                return i;
//        return n;
//    }
//    int query(int l, int r) {
//        if (l < 0 or r > n - 1 or l > r) {
//            std::cout << "Invalid operation." << std::endl;
//            exit(0);
//        }
//        m++;
//        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//    }
//}
//int query (int l, int r) {
//    return grader::query(l, r);
//}
//
//signed main() {
//    int c, t, m = 0;
//    freopen("perm.in", "r", stdin);
//    freopen("perm.out", "w", stdout);
//    std::cin >> c >> t;
//    init(c, t);
//    for (int i = 1; i <= t; i++) {
//        int n;
//        std::cin >> n;
//        std::vector<int> p(n);
//        for (int j = 0; j < n; j++) std::cin >> p[j];
//        grader::n = n;
//        grader::m = 0;
//        grader::p = p;
//        auto q = perm(n);
//        if (static_cast<int>(q.size()) != n) {
//            std::cout << "Invalid operation." << std::endl;
//            return 0;
//        }
//        std::vector<int> f(n);
//        for (int j = 0; j < n; j++) {
//            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
//                std::cout << "Wrong answer." << std::endl;
//                return 0;
//            }
//            f[q[j]] = 1;
//        }
//        for (int l = 0; l < n; l++)
//            for (int r = l + 1; r < n; r++) {
//                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
//                if (resp != resq) {
//                    std::cout << "Wrong answer." << std::endl;
//                    return 0;
//                }
//            }
//        m = std::max(m, grader::m);
//    }
//    std::cout << "Correct.\n" << m << std::endl;
//    return 0;
//}
