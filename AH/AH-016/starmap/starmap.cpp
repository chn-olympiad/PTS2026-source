#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
namespace bas {
    int val[30], state[30];
    vector <int> vec;
    void clear() {
        for(int i = 0; i <= 28; i++) val[i] = state[i] = 0;
        vec.clear();
    }
    void Ins(int x) {
        int cp = x, st = 0;
        for(int i = 28; i >= 0; i--)
            if((x >> i) & 1) {
                if(!val[i]) {
                    val[i] = x;
                    st ^= (1 << (vec.size()));
                    state[i] = st;
                    vec.push_back(cp);
                    break;
                }
                x ^= val[i];
                st ^= state[i];
            }
    }
}

int ind[15][15], val[(1 << 27) + 10];
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    bas::clear();

    int tot = 0;
    vector < pair <int, int> > edge;
    for(int i = 1; i <= n; i++)
        for(int j = i + 1; j <= n; j++)
            edge.push_back(make_pair(i, j)), 
            ind[i][j] = ind[j][i] = ++tot;
    int org = 0;
    for(int i = 0; i < u.size(); i++) {
        int ux = u[i], vx = v[i];
        org |= (1 << (ind[ux][vx] - 1));
    }

    for(int S = 0; S < (1 << n); S++) {
        if(__builtin_popcount(S) == k) {
            int tmp = 0;
            for(int i = 1; i <= n; i++)
            for(int j = i + 1; j <= n; j++)
                if(((S >> (i - 1)) & 1) && ((S >> (j - 1)) & 1))
                    tmp |= (1 << (ind[i][j] - 1));
            bas::Ins(tmp);
        }
    }  
    int ans = 0;
    int w = bas::vec.size(), state = 0;
    
    int res = org;
    for(int i = tot - 1; i >= 0; i--)
        if(!((res >> i) & 1)) {
            res ^= bas::val[i];
            state ^= bas::state[i];
        }
    ans = __builtin_popcount(res);
    if(ans != tot) {
        ans = __builtin_popcount(org), state = 0;
        val[0] = org;
        for(int S = 1; S < (1 << w); S++) {
            val[S] = (val[S - (S & (-S))] ^ bas::vec[__lg(S & (-S))]);
            int t = __builtin_popcount(val[S]);
            if(t > ans) {
                ans = t;
                state = S;
            }
        }
    }
    report(ans);
    for(int i = 0; i < w; i++) {
        if((state >> i) & 1) {
            int eds = bas::vec[i];
            int vds = 0;
            for(int j = 0; j < tot; j++)
                if((eds >> j) & 1) {
                    vds |= (1 << (edge[j].first - 1));
                    vds |= (1 << (edge[j].second - 1));
                }
            vector <int> tmp;
            for(int j = 0; j < n; j++)
                if((vds >> j) & 1)
                    tmp.push_back(j + 1); 
            invert(tmp);
        }
    }
}  