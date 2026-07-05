#include "starmap.h"
using namespace std;
#include<bits/stdc++.h>
#define _for(i, a, b) for(int i = (a); i <= (b); ++i)
#define _rfo(i, a, b) for(int i = (a); i <= (b); --i)
#define FOR(i, a, b) for(int i = (a); i < (b); ++i)
using VI = vector<int>;
using LL = long long;
const int NN = 505;
bitset<NN> G[NN];
void init(int c, int t) {
    return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    _for(i, 1, n) G[i].reset();
    FOR(i, 0, m) G[u[i]].set(v[i]);
    if(k == 2){
        int ans = min(m + p, n * (n - 1) / 2), res = ans - m;
        report(ans);
        _for(i, 1, n){
            if(!res) break;
            _for(j, i + 1, n) if(res && !G[i][j]) invert({i, j}), --res;
        }
    }else report(min(1ll * n * (n - 1) / 2, 1ll* m + (LL)(k - 1) * k / 2 * p));

}
