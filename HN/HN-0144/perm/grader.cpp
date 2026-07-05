#include <bits/stdc++.h>
#include "perm.h"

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
            std::cout << "Invalid operation." << std::endl;
            exit(0);
        }
        m++;
        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}
int query (int l, int r) {
    return grader::query(l, r);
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
        grader::n = n;
        grader::m = 0;
        grader::p = p;
        auto q = perm(n);
        if (static_cast<int>(q.size()) != n) {
            std::cout << "Invalid operation." << std::endl;
            return 0;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Invalid operation." << std::endl;
                for (int i = 0;i < n;i++){
                        std::cout << q[i] << " ";
                    }
                    std::cout << std::endl;
                return 0;
            }
            f[q[j]] = 1;
        }
        
        for (int l = 0; l < n; l++){
            std::vector<int> sp(n + 1),sq(n + 1);
            for (int i = 0;i <= n;i++){
                sp[i] = 0,sq[i] = 0;
            }
            for (int r = l,resp = 0,resq = 0; r < n; r++) {
                sp[p[r]] = sq[q[r]] = 1;
                for (;sp[resp];resp++){
                }
                for (;sq[resq];resq++){
                }
                if (resp != resq) {
                    std::cout << "Wrong answer." << i << " " << l << " " << r << " " << resp << " " << resq<< std::endl;
                    for (int i = 0;i < n;i++){
                        std::cout << q[i] << " ";
                    }
                    std::cout << std::endl;
                    return 0;
                }
            }
        }
        m = std::max(m, grader::m);
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}
/*
72 29 30 31 26 27 28 32 33 34 35 36 6 7 8 9 0
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0
*/