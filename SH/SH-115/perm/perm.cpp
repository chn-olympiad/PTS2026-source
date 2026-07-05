#include "perm.h"
#include <bits/stdc++.h>
const int N = 3e4;
int pl[N + 5], pr[N + 5], mt[N + 5];
std::bitset<N + 5> vis;

void init(int c, int t) {
    return;
}

bool dfs(int u){
    for(int v = pl[u]; v <= pr[u]; ++ v) if(!vis[v]){
        vis.set(v);
        if(mt[v] == -1 || dfs(mt[v])){
            mt[v] = u;
            return 1;
        }
    }
    return 0;
}

#define min(x, y) ((x) < (y) ? (x) : (y))
#define max(x, y) ((x) > (y) ? (x) : (y))
std::vector<int> perm(int n) {
    memset(pl, 0xff, sizeof(pl));
    memset(pr, 0xff, sizeof(pr));
    memset(mt, 0xff, sizeof(mt));
    int l = 0, r = n - 1, m, k;
    while(l <= r){
        m = l + r >> 1;
        if(query(0, m)){
            k = m;
            r = m - 1;
        }
        else l = m + 1;
    }
    pl[0] = pr[0] = k;
    for(int i = 1, ll = k, rr = k; i < n; ++ i){
        const int t = query(ll, rr);
        if(t > i){
            for(; i < t; ++ i){
                #ifdef DEBUG
                std::cout << i << "->" << t << ' ' << ll << ' ' << rr << '\n';
                #endif // DEBUG
                pl[i] = ll + 1;
                pr[i] = rr - 1;
            }
            -- i;
        }
        else if(query(ll, n - 1) > i){
            l = rr, r = n - 1;
            while(l <= r){
                m = l + r >> 1;
                if(query(ll, m) > i){
                    k = m;
                    r = m - 1;
                }
                else l = m + 1;
            }
            pl[i] = pr[i] = k;
            ll = min(ll, k);
            rr = max(rr, k);
        }
        else{
            l = 0, r = ll;
            while(l <= r){
                m = l + r >> 1;
                if(query(m, rr) > i){
                    k = m;
                    l = m + 1;
                }
                else r = m - 1;
            }
            pl[i] = pr[i] = k;
            ll = min(ll, k);
            rr = max(rr, k);
        }
    }
    #ifdef DEBUG
    for(int i = 0; i < n; ++ i) std::cout << pl[i] << ' ' << pr[i] << '\n';
    #endif // DEBUG
    for(int i = 0; i < n; ++ i){
        vis.reset();
        dfs(i);
    }
    std::vector<int> res;
    for(int i = 0; i < n; ++ i) res.emplace_back(mt[i]);
    return res;
}
