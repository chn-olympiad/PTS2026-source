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

using namespace std;

const int N = 3e4 + 5;
int a[N], pos, buc[N];

void init(int c, int t) {
    return;
}

std::vector<int> perm(int n) {
    pos = 0;
    for (int i = 0; i <= n + 2; i ++) {
        a[i] = -1, buc[i] = 0;
    }

    for (int l = 0, r = n - 1, mid; l <= r; ) {
        mid = (l + r) / 2;
        int req = query(l, mid);
        if (req > 0) {
            r = (pos = mid) - 1;
        } else {
            l = mid + 1;
        }
    }
    a[pos] = 0;
    int dir = (query(1, pos) == 1);

    cout << pos << " " << dir << endl;
    
    int mx = 1;
    if (dir == 0) {
        for (int i = pos - 1; i >= 0; i --) {
            int req = query(i, pos);
            if (req > mx) {
                for(int j = i; j <= i + (req - mx) - 1; j ++) {
                    a[j] = mx + (j - i + 1) - 1;
                    buc[a[j]] = 1;
                }
                mx = req;
            }
        }
    } else {
        for (int i = pos + 1; i < n; i ++) {
            int req = query(pos, i);
            if (req > mx) {
                for (int j = i; j >= i - (req - mx) + 1; j --) {
                    a[j] = mx + (i - j + 1) - 1;
                    buc[a[j]] = 1;
                }
                mx = req;
            }
        }
    }
    
    if (dir == 0) {
        for (int i = pos, j = n - 1; i >= 0; i --, j --) {
            for(; j >= 0 && buc[j] == 1; j --);
            for(; i > 0 && a[i] != -1; i --);
            a[i] = j, buc[j] = 1;
        }
        for (int i = pos, j = 0; i < n; i ++, j ++) {
            for(; j <= n - 1 && buc[j] == 1; j ++);
            for(; i < n && a[i] != -1; i ++);
            a[i] = j, buc[j] = 1;
        }
    } else {
        for (int i = pos, j = n - 1; i < n; i ++, j --) {
            for(; j >= 0 && buc[j] == 1; j --);
            for(; i < n && a[i] != -1; i ++);
            a[i] = j, buc[j] = 1;
        }
        for (int i = 1, j = 0; i <= pos; i ++, j ++) {
            for(; j <= n - 1 && buc[j] == 1; j ++);
            for(; i < n && a[i] != -1; i ++);
            a[i] = j, buc[j] = 1;
        }
    }
    
    std::vector<int> ans;
    for (int i = 1; i <= n; i ++) {
        ans.push_back(a[i]);
    }
    cout << ans.size() << endl;
    return ans;
}

signed main() {
    freopen("perm.in", "r", stdin);
    freopen("perm.out", "w", stdout);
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
                std::cout << "Wrong answer." << std::endl;
                return 0;
            }
            f[q[j]] = 1;
        }
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    std::cout << "Wrong answer." << std::endl;
                    return 0;
                }
            }
        m = std::max(m, grader::m);
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}
