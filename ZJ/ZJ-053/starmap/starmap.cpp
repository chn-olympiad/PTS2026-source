#include "starmap.h"
#include <unordered_map>
#include <algorithm>
using namespace std;

bool flag;
void init(int c, int t) {
    flag = t <= 4;
}

using ull = unsigned long long;

unsigned e[10], te[10];
unordered_map<ull, bool> mp;
unsigned cho[80];
int ct, _N;

inline bool in(unsigned a, unsigned b) {
    return (a & b) == a;
}

bool dfs() {
    int n = _N;
    bool F = true;
    for (int i = 1; i <= n; ++i) {
        unsigned msk = (1u << n) - 1 - (1u << (i - 1));
        te[i] = e[i] & msk;
        F &= in(msk, e[i]);
    }
    if (F) return true;
    sort(te + 1, te + n + 1);
    ull x = 0;
    for (int i = 1; i <= n; ++i) x = x * 131 + te[i];
    if (mp.count(x)) return false;
    mp[x] = true;
    for (int i = 1; i <= ct; ++i) {
        unsigned S = cho[i];
        for (int u = 1; u <= n; ++u) {
            if (S & 1u << (u - 1)) {
                e[u] ^= S;
            }
        }
        if (dfs()) {
            vector<int> tmp;
            for (int u = 1; u <= n; ++u) {
                if (S & 1u << (u - 1)) {
                    tmp.emplace_back(u);
                }
            }
            // printf("invert { ");
            // for (int x : tmp)
            //     printf("%d, ", x);
            // puts("}");
            invert(tmp);
            return true;
        }
        for (int u = 1; u <= n; ++u) {
            if (S & 1u << (u - 1)) {
                e[u] ^= S;
            }
        }
    }
    return false;
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    _N = n;
    report(n * (n - 1) / 2);
    if (!flag) {
        return;
    }
    for (int i = 1; i <= n; ++i) {
        e[i] = 0;
    }
    for (int i = 0; i < m; ++i) {
        int u_ = u[i], v_ = v[i];
        e[u_] |= 1u << (v_ - 1);
        e[v_] |= 1u << (u_ - 1);
    }
    ct = 0;
    for (unsigned s = 0; s < 1u << n; ++s) {
        if ((int)__builtin_popcount(s) != k) {
            continue;
        }
        cho[++ct] = s;
    }
    mp.clear();
    mp.reserve(10000);
    dfs();
}

// g++ -std=gnu++14 -O2 -static -Wall -Wextra -Wconversion -Wshadow -DXuYueming grader.cpp starmap.cpp -o starmap
