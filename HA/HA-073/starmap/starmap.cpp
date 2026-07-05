#include<bits/stdc++.h>
#include "starmap.h"
#define mp make_pair
#define fi first
#define se second
using namespace std;
const int N = 520;
int id[N][N];
void init(int c, int t){
    return;
}
// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
int n, m, k, p, ans, res;
vector<pair<int, int> > v;
void dfs1(int i, int tmp, int now){
    if(i == v.size()){
        if(__builtin_popcount(tmp) > ans){
            ans = __builtin_popcount(tmp);
            res = now;
        }
        return;
    }
    dfs1(i + 1, tmp ^ v[i].se, now | (1 << i));
    dfs1(i + 1, tmp, now);
    return;
}
void starmap(int N2, int M2, int K2, int P2, std::vector<int> U, std::vector<int> V){
    n = N2, m = M2, k = K2, p = P2;
    {
        int idx = 0;
        for(int i = 1; i <= n; i ++){
            for(int j = i + 1; j <= n; j ++){
                id[i][j] = idx++;
            }
        }
    }
    int be = 0;
    for(int i = 0; i < m; i ++){
        be |= 1 << id[U[i]][V[i]];
    }
    int ma = 1 << n;
    v.clear();
    for(int now = 0; now < ma; now ++){
        if(__builtin_popcount(now) == k){
            int tmp = 0;
            for(int i = 1; i <= n; i ++){
                for(int j = i + 1; j <= n; j ++){
                    if((now >> i - 1 & 1) && (now >> j - 1 & 1)){
                        tmp |= 1 << id[i][j];
                    }
                }
            }
            v.push_back(mp(now, tmp));
        }
    }
    pair<int, int> pa[52];
    for(int i = 0; i < 52; i ++){
        pa[i] = mp(-1, -1);
    }
    for(auto &t : v){
        auto tmp = t;
        for(int i = 30; i >= 0; i --){
            if(t.se >> i & 1){
                if(pa[i] == mp(-1, -1)){
                    pa[i] = tmp;
                    break;
                }
                else{
                    t.se ^= pa[i].se;
                }
            }
        }
    }
    v.clear();
    for(int i = 0; i < 52; i ++){
        if(pa[i] != mp(-1, -1)){
            v.push_back(pa[i]);
        }
    }
    assert(v.size() <= 28);
    ma = 1 << v.size();
    ans = -1, res = 0;
    dfs1(0, be, 0);
    // for(int now = 0; now < ma; now ++){
    //     int tmp = be;
    //     for(int i = 0; i < v.size(); i ++){
    //         if(now >> i & 1){
    //             tmp ^= v[i].se;
    //         }
    //     }
    //     if(__builtin_popcount(tmp) > ans){
    //         ans = __builtin_popcount(tmp);
    //         res = now;
    //     }
    // }
    report(ans);
    for(int i = 0; i < v.size(); i ++){
        if(res >> i & 1){
            vector<int> s;
            for(int j = 0; j < n; j ++){
                if(v[i].fi >> j & 1){
                    s.push_back(j + 1);
                }
            }
            invert(s);
        }
    }
    return;
}