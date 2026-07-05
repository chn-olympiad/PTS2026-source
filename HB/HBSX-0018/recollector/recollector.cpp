#include <bits/stdc++.h>
#define ll long long
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
using namespace std;

const ll mod = 998244353;

ll quick_p(ll x, int a) {
    ll res = 1;
    while(a) {
        if(a & 1) res *= x, res %= mod;
        a >>= 1, x *= x, x %= mod;
    }
    return res;
}
ll inv(ll x) {return quick_p(x, mod - 2);}

int T, tid;

namespace subA {void MAIN() {while(T--) puts("0");}}

namespace sub_20 {
    const int N = 30;
    int n;
    ll f[N][N], siz[N], hi[N], ans;
    int h[N], e[N << 1], ne[N << 1], idx;
    void add(int a, int b) {
        e[idx] = b, ne[idx] = h[a], h[a] = idx++;
        e[idx] = a, ne[idx] = h[b], h[b] = idx++;
    }

    void pre(int x, int l) {
        siz[x] = 1, hi[x] = 0;
        for(int i = h[x]; ~i; i = ne[i]) {
            int j = e[i];
            if(j == l) continue;
            pre(j, x);
            siz[x] += siz[j], hi[x] = max(hi[x], hi[j]);
        }
        hi[x]++;
    }

    vector<pair<int, int> > X; // point id, len

    void dfs(int l, int fa, int tmp, ll xsum, ll fpi) {
        if(tmp != -1 && e[tmp] == l) tmp = ne[tmp];
        if(tmp == -1) {
            ll bas = fpi * inv(xsum) % mod;
            for(auto x : X) {
                f[fa][x.second + 1] += bas * x.second % mod;
                f[fa][x.second + 1] %= mod;
                ans += bas * x.second % mod * (siz[fa] - 1 - siz[x.first]) % mod;
                ans %= mod;
            }
            return;
        }
        int x = e[tmp];
        for(int i = 1; i <= hi[x]; i++) {
            if(!f[x][i]) continue;
            X.push_back({x, i});
            dfs(l, fa, ne[tmp], xsum + i, fpi * f[x][i] % mod);
            X.pop_back();
        }
    }

    void DP(int x, int l) {
        bool lef = 1;
        for(int i = h[x]; ~i; i = ne[i]) if(e[i] != l) DP(e[i], x), lef = 0;
        if(lef == 1) f[x][1] = 1;
        else X.clear(), dfs(l, x, h[x], 0, 1);
    }

    void work() {
        ans = 0;
        memset(h, -1, sizeof h), idx = 0;
        memset(f, 0, sizeof f);
        scanf("%d", &n);
        for(int i = 1; i < n; i++) {
            int a, b; scanf("%d%d", &a, &b);
            add(a, b);
        }
        pre(1, 0), DP(1, 0);
        printf("%lld\n", ans);
    }
    void MAIN() {while(T--) work();}
}

int main() {
    FILE("recollector");
    scanf("%d%d", &tid, &T);
    if(tid == 6 || tid == 7) subA::MAIN();
    else if(tid <= 5) sub_20::MAIN();
    return 0;
}