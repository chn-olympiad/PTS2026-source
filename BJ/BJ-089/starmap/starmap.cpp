#include <bits/stdc++.h>
#include "starmap.h"

using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128_t;
using u128 = __uint128_t;
const int MAXN = 510;
int pc;
std::bitset<MAXN> bs[MAXN];
int ans;
std::vector<std::vector<int>> path;
std::mt19937_64 random_gen(time(nullptr) ^ clock());

void reset_bs(int n, int m, const std::vector<int>& u, const std::vector<int>& v) {
    for (int i = 1; i <= n; ++i) {
        bs[i].reset();
    }
    for (int i = 0; i < m; ++i) {
        bs[u[i]][v[i]] = 1;
    }
}

int get_count(int n) {
    int res = 0;
    for (int i = 1; i <= n; ++i) {
        res += bs[i].count();
    }
    return res;
}

int gen(int n) {
    return (random_gen() % n + n) % n + 1;
}

void rand_step(std::vector<int>& step, int n, int k) {
    step.clear();
    std::vector<uint8_t> used(n + 1);
    while (k--) {
        int x = gen(n);
        while (used[x]) x = gen(n);
        used[x] = 1;
        step.emplace_back(x);
    }
}

void calc(int n, int k, int p, int m, const std::vector<int>& ur, const std::vector<int>& vr) {
    reset_bs(n, m, ur, vr);
    std::vector<std::vector<int>> cur_s;
    while (p--) {
        std::vector<int> step;
        rand_step(step, n, k);
        std::sort(step.begin(), step.end());
        for (int i = 0; i < (int) step.size(); ++i) {
            for (int j = i + 1; j < (int) step.size(); ++j) {
                bs[step[i]][step[j]] = bs[step[i]][step[j]] ^ 1;
            }
        }
        cur_s.emplace_back(step);
        if (ans < get_count(n)) {
            ans = get_count(n);
            path = cur_s;
        }
    }
}

void solve(int n, int m, int k, int p, const std::vector<int>& ur, const std::vector<int>& vr) {
    ans = get_count(n);
    path.clear();
    clock_t st = clock();
    while ((clock() - st) < 0.1 * CLOCKS_PER_SEC) {
        calc(n, k, p, m, ur, vr);
    }
    report(ans);
    for (const std::vector<int>& cur : path) {
        invert(cur);
    }
}

void init(int c, int t) {
    pc = c;
    return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    solve(n, m, k, p, u, v);
}
