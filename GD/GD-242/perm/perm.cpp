#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
#define MAXN 30005

bool St;

pair<int, int> st[MAXN]; bool vis[MAXN];
void init(int c, int t){for (int i(0); i<MAXN; ++i) st[i] = {-1, 0};}
vector<int> perm(int n){
    memset(vis, 0, sizeof(vis));
    vector<int> pr(n, 0), sf(n, 0); int v(n-1); vector<int> ans(n, 0);
    for (int i(0); i+1<n; ++i){int p(query(i+1, n-1)); pr[i] = p; if (!p){v = i; break;}}
    // for (int i(0); i<n; ++i) cerr << pr[i] << ' '; cerr << '\n';
    for (int i(n-1); i>v; --i){int p(query(0, i-1)); sf[i] = p;}
    for (int i(1), l(0); i<n; ++i) if (pr[i] ^ pr[l]) st[pr[l]] = {l, i-1}, vis[pr[l]] = 1, l = i;
    for (int i(n-2), r(n-1); ~i; --i) if (sf[i] ^ sf[r]) st[sf[r]] = {i+1, r}, vis[sf[r]] = 1, r = i;
    vector<int> vec; for (int i(1); i<n; ++i) if (!vis[i]) vec.push_back(i);
    // for (auto i: vec) cerr << i << ' '; cerr << '\n';
    for (int i(n-1); ~i; --i) if (~st[i].first){
        auto [l, r] = st[i];
        // assert(r < v || l > v);
        // cerr << i << ' ' << l << ' ' << r << '\n';
        if (r < v){
            ans[l] = pr[l]; for (int i(l+1); i<=r; ++i) ans[i] = vec.back(), vec.pop_back();
        }else{
            ans[r] = sf[r]; for (int i(l); i<r; ++i) ans[i] = vec.back(), vec.pop_back();
        }
        st[i] = {-1, 0};
    }
    // for (int i(0); i<n; ++i) cerr << ans[i] << ' '; cerr << '\n';
    // for (int i(0); i<n; ++i) cerr << pr[i] << ' '; cerr << '\n';
    // for (int i(0); i<n; ++i) cerr << sf[i] << ' '; cerr << '\n';
    return ans;
}

bool Ed;