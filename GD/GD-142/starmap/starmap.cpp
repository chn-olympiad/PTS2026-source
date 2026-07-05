#include <iostream>
#include <algorithm>
#include <random>
#include <bitset>
#include <math.h>
#include "starmap.h"
#define rep(i,a,b) for(int i(a);i<=(b);++i)

std::mt19937 rnd(std::random_device{}());

void init(int c, int t) {

}


const int N = 507, M = 160;
typedef std::bitset<M> eb;
int id[N][N]; std::pair<int, int> df[M];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    int idx = 0; rep(i, 1, n) rep(j, i+1, n) id[i][j] = id[j][i] = ++idx, df[idx] = {i, j};
    static int w[N]; int top=0; rep(i, 1, n) w[i] = i;
    std::shuffle(w + 1, w + n + 1, rnd);
    
    auto gen = [&]() {
        if(top + k - 1 > n) {
            std::shuffle(w + 1, w + n + 1, rnd);
            top = 1;
        }
        int r = top + k - 1; eb res;
        rep(i, top, r) rep(j, i+1, r) res[id[w[i]][w[j]]] = 1;
        top += k;
        return res;
    };

    auto orig = [&](eb x1) {
        static int vis[N];
        for(int i = 1; i <= idx; ++i) {
            if(x1[i]) vis[df[i].first] = vis[df[i].second] = 1;
        }
        std::vector<int> res;
        rep(i, 1, n) if(vis[i]) res.push_back(i), vis[i] = 0;
        return res;
    };

    eb init;
    for(int i = 0; i < m; ++i) init[id[u[i]][v[i]]] = 1;

    auto access = [&](const eb& obj) {
        return obj.count();
    };

    static eb opt[N]; int cnt = 0;
    auto SA = [&]() {
        eb x1 = init;
        int best = 0;

        int now = access(x1);
        for(double T = 1e6; T > 1e-6; T *= 0.99998) {
            if(cnt < p && rnd() % 10 != 0) {
                eb nex = gen(), x2 = x1 ^ nex;
                int next = access(x2), diff = next - now;
                if(diff > 0 || exp(diff / T) >= 1. * rnd() / rnd.max()) {
                    opt[++cnt] = nex, x1 = x2, now = next;
                    best = std::max(best, now);
                }
            } else if(cnt) {
                int x = rnd() % cnt + 1; std::swap(opt[x], opt[cnt]);
                eb x2 = x1 ^ opt[cnt];
                int next = access(x2), diff = next - now;
                if(diff > 0 || exp(diff / T) >= 1. * rnd() / rnd.max()) {
                    --cnt, x1 = x2, now = next;
                    best = std::max(best, now);
                }
            }
        }

        return x1.count();
    };
    
    int r1 = SA();

// std::cerr << cnt << ' ' << p << "\n";
    report(r1);
    for(int i = 1; i <= cnt; ++i) {
        invert(orig(opt[i]));
    }
}
