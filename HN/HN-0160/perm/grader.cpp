#include <bits/stdc++.h>
#include "perm.h"

struct grader {
    int n, m;
    std::vector<int> p, pre, suf;
    void init() {
        int n = p.size();
        pre.resize(n, 0), suf.resize(n, 0);
        for (int i = 0, t = n; i < n; i ++) {
            pre[i] = t, t = std::min(t, p[i]);
        }
        for (int i = n - 1, t = n; i >= 0; i --) {
            suf[i] = t, t = std::min(t, p[i]);
        }
    }
    int ask(int l, int r) {
        return std::min(pre[l], suf[r]);
    }
    int query(int l, int r) {
        if (l < 0 or r > n - 1 or l > r) {
            std::cout << "Invalid operation." << std::endl;
            exit(0);
        }
        m++;
        return std::min(pre[l], suf[r]);
    }
} b1, b2;
int query (int l, int r) {
    return b1.query(l, r);
}

signed main() {
    int c, t, m = 0;
    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n;
        std::cin >> n;
        std::vector<int> p(n);
        for (int j = 0; j < n; j++) std::cin >> p[j];
        b1.n = n;
        b1.m = 0;
        b1.p = p;
        b1.init();
        // std::cout << "the next heige = \n";
        // for (int j = 0; j < n; j++) std::cout << p[j] << " \n"[j == n -1];
        auto q = perm(n);
        if (static_cast<int>(q.size()) != n) {
            std::cout << "Invalid operation." << std::endl;
            return 0;
        }
        std::vector<int> f(n);
        // std::cerr << "your answer is: \n";
        // for (int j = 0; j < n; j ++)
        //     std::cerr << q[j] << " \n"[j == n - 1];
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer." << std::endl;
                return 0;
            }
            f[q[j]] = 1;
        }
        b2.n = n, b2.m = 0, b2.p = q, b2.init();
        for (int l = 0; l < n; l ++)
            if (b1.pre[l] != b2.pre[l]){
                std::cout << "Wrong answer." << std::endl;
                return 0;
            }
        for (int l = 0; l < n; l ++)
            if (b1.suf[l] != b2.suf[l]){
                std::cout << "Wrong answer." << std::endl;
                return 0;
            }
        m = std::max(m, b1.m);
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}
