#include "starmap.h"
#include <bits/stdc++.h>
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    std::vector<std::vector<int>> a(n + 1, std::vector<int>(n + 1));
    std::vector<std::vector<int>> ans;
    auto upd = [&](std::vector<int> _s) {
        for(int i = 0; i < _s.size(); i++) {
            for(int j = 0; j < _s.size(); j++) {
                a[_s[i]][_s[j]] ^= 1;
            }
        }
        ans.emplace_back(_s);
    };
    auto getcnt = [&]() {
        int res = 0;
        for(int i = 1; i < n; i++) {
            for(int j = i + 1; j <= n; j++) {
                res += a[i][j];
            }
        }
        return res;
    };
    auto uniq = [&]() {
        for(auto &vec : ans) std::sort(vec.begin(), vec.end());
        std::sort(ans.begin(), ans.end());
        ans.erase(std::unique(ans.begin(), ans.end()), ans.end());
    };
    for(int i = 0; i < m; i++) a[u[i]][v[i]] = a[v[i]][u[i]] = 1;
    if(k == 3) {
        for(int i = 1; i < n; i++) {
            for(int j = i + 1; j < n; j++) {
                if(!a[i][j]) {
                    upd({i, j, n});
                }
            }
        }
        std::vector<int> _qwq;
        for(int i = 1; i < n; i++) {
            if(!a[i][n]) _qwq.push_back(i);
        }
        for(int i = 0; i + 1 < _qwq.size(); i += 2) {
            upd({_qwq[i], _qwq[i + 1], n});
        }
        report(getcnt());
        for(auto &vec : ans) invert(vec);
        return;
    }
    // std::cerr << n << "," << k << "," << p << "\n";
    auto magic = [&](int u, std::vector<int> v) {
        for(int w : v) {
            std::vector<int> qwq = {u};
            for(int t : v) {
                if(t != w) qwq.push_back(t);
            }
            upd(qwq);
        }
    };
    if(k % 2 == 0) {
        int _cnt = getcnt();
        int _tot = n * (n - 1) / 2;
        if(k % 4 == 2) report(_tot);
        if(k % 4 == 0) report(_tot - ((_tot ^ _cnt) & 1));
        for(int i = 1; i < n; i++) {
            std::vector<int> nxt;
            for(int j = 1; j <= n; j++) {
                if(a[i][j]) nxt.push_back(j);
            }
            
        }
        
        return;
    } else {
        for(int i = 1; i < n; i++) {
            for(int j = i + 1; j < n; j++) {
                if(!a[i][j]) {
                    upd({i, j, n});
                }
            }
        }
        std::vector<int> _qwq;
        for(int i = 1; i < n; i++) {
            if(!a[i][n]) _qwq.push_back(i);
        }
        for(int i = 0; i + 1 < _qwq.size(); i += 2) {
            upd({_qwq[i], _qwq[i + 1], n});
        }
        report(getcnt());
        return;
    }
}
