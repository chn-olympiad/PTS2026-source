#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#include <bitset>
#include <queue>
#include "starmap.h"
using namespace std;
typedef long long LL;

const int MAX_N = 507, MAX_P = 2e5+5;

int Case, n, m, k, p, bian, cnt_p;
bitset<MAX_N> e[MAX_N];
vector<int> fang[MAX_P];

void report (int);
void invert (vector<int>);

void init (int c, int t) {
    Case = c;
}

inline void update_edge (int x, int y) {
    if(e[x][y]) {
        e[x][y] = e[y][x] = 0;
        -- bian;
    }
    else {
        e[x][y] = e[y][x] = 1;
        ++ bian;
    }
}

inline void output_fang (int pp) {
    for(int i = 1; i <= pp; i ++) {
        invert(fang[i]);
    }
}

struct Side_t {
    int u, v;

    Side_t () {
        u = v = 0;
    }

    Side_t (int u_, int v_) {
        if(u_ > v_) swap(u_, v_);
        u = u_, v = v_;
    }
};

namespace try_1_k_3 {

    queue<Side_t> q;

    void run () {
        for(int i = 1; i <= n; i ++) {
            for(int j = i+1; j <= n; j ++) {
                if(!e[i][j]) q.push(Side_t(i, j));
            }
        }
        while(!q.empty() && cnt_p < p) {
            int u = q.front().u, v = q.front().v;
            q.pop();
            if(e[u][v]) continue;
            for(int i = 1; i <= n; i ++) {
                if(i == u || i == v) continue;
                if(e[u][i] && e[v][i]) continue;
                update_edge(u, i);
                update_edge(v, i);
                update_edge(u, v);
                ++ cnt_p;
                fang[cnt_p].push_back(u);
                fang[cnt_p].push_back(v);
                fang[cnt_p].push_back(i);
                if(!e[u][i]) q.push(Side_t(u, i));
                if(!e[v][i]) q.push(Side_t(v, i));
                break;
            }
        }
        report(bian);
        output_fang(cnt_p);
    }
}

namespace try_2 {

    const int MAX_N = 22;

    queue<Side_t> q;

    int ch[MAX_N];

    bool choose (int u, int alk) {
        if(alk == k) {
            int has = 0, no_has = 0;
            for(int i = 1; i <= k; i ++) {
                for(int j = i+1; j <= k; j ++) {
                    if(e[ch[i]][ch[j]]) ++ has;
                    else ++ no_has;
                }
            }
            if(has < no_has) {
                for(int i = 1; i <= k; i ++) {
                    for(int j = i+1; j <= k; j ++) {
                        update_edge(ch[i], ch[j]);
                    }
                }
                ++ cnt_p;
                fang[cnt_p].resize(k);
                for(int i = 0; i < k; i ++) {
                    fang[cnt_p][i] = ch[i+1];
                }
                return true;
            }
            return false;
        }
        if(u == n+1) return false;
        ch[alk+1] = u;
        if(choose(u+1, alk+1)) return true;
        ch[alk+1] = 0;
        return choose(u+1, alk);
    }

    void run () {
        while(choose(1, 0));
        report(bian);
        output_fang(cnt_p);
    }
}

void starmap (int N_, int M_, int K_, int P_, vector<int> U_, vector<int> V_) {
    n = N_, m = M_, k = K_, p = P_;
    bian = cnt_p = 0;
    for(int i = 1; i <= n; i ++) {
        e[i].reset();
    }
    for(int i = 0; i < int(U_.size()); i ++) {
        update_edge(U_[i], V_[i]);
    }
    for(int i = 1; i <= p; i ++) {
        fang[i].clear();
    }
    if(Case <= 4) {
        try_2::run();
        return;
    }
    if(5 <= Case && Case <= 7) {
        try_1_k_3::run();
        return;
    }
}
