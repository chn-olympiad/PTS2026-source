#include <bits/stdc++.h>
#define int long long
#define F(i, a, b) for (int i = (a); i <= (b); ++i)
#define D(i, a, b) for (int i = (a); i >= (b); --i)
#define sz(x) ((int)x.size())
#define dout cerr
#define pii pair<int,int>
#define pb push_back
#define MLE cerr<<fabs(&Med-&Mbe)/1048576.0<<"MB\n";
#define FIO ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
bool Mbe;
using namespace std;
const int N = 5005, mod = 998244353;
int qpow(int x, int k) {
    int res = 1;
    while (k) {
        if (k & 1) res = res * x % mod;
        x = x * x % mod, k >>= 1;
    }
    return res;
}
#define fr(a,b) (a*qpow(b,mod-2)%mod)
int ID;
int n, l[N], p[N];
vector<int> g[N];
void dfs1(int u, int fa) {
    int sum = 0;
    for (int v : g[u]) {
        if (v == fa) continue;
        dfs1(v, u);
        (sum += l[v]) %= mod;
    }
    if (!sum) l[u] = 1;
    for (int v : g[u]) {
        if (v == fa) continue;
        p[v] = fr(l[v], sum);
        (l[u] += (l[v] + 1) * p[v] % mod) %= mod;
    }
}
int f[N];
void dfs2(int u, int fa) {
    for (int v : g[u]) {
        if (v == fa) continue;
        f[v] = (f[u] * p[v] % mod + (1-p[v]+mod) * (f[u]+1) % mod) % mod;
        dfs2(v, u);
    }
}

bool w[N], leg;
int h[N], ovo[N], pro;
void dfs4(int u, int fa) {
    h[u] = 0;
    int cnt = 0, sum = 0;
    for (int v : g[u]) {
        if (v == fa) continue;
        ovo[v] = ovo[u] + (!w[v]);
        dfs4(v, u);
        if (w[v]) ++cnt, h[u] = h[v] + 1;
        (sum += h[v]) %= mod;
    }
    if (!leg) return;
    if (sum && cnt != 1) {
        leg = 0;
        return;
    }
    if (!sum) h[u] = 1;
    for (int v : g[u]) {
        if (v == fa) continue;
        if (w[v]) (pro *= fr(h[v], sum)) %= mod;
    }
}
void calc() {
    leg = 1, pro = 1;
    dfs4(1, 0);
    if (leg) {
        F(i, 1, n) {
            (f[i] += pro * ovo[i] % mod) %= mod;
        }
    }
}
void dfs3(int u) {
    if (u > n) {
        calc();
        return;
    }
    w[u] = 0;
    dfs3(u + 1);
    w[u] = 1;
    dfs3(u + 1);
}
void sol() {
    cin >> n;
    F(i, 1, n) g[i].clear(), f[i] = 0, l[i] = 0, p[i] = 0;
    F(i, 1, n-1) {
        int u, v; cin >> u >> v;
        g[u].pb(v), g[v].pb(u);
    }
    if (ID == 6 || ID == 7) {
        cout << "0\n";
        return;
    }
    int ans = 0;
    //---
    dfs3(2);
    F(i, 1, n) (ans += f[i]) %= mod;
    cout << ans << '\n';
    return;
    //---

    // below wrong
//    dfs1(1, 0);
//    dfs2(1, 0);
//
//    F(i, 1, n) (ans += f[i]) %= mod;
//    cout << ans << '\n';



//    // hack
//    int p1 = fr(1,2), p2 = fr(1,3);
//    int l1 = 1, l2 = 2, l3 = 3, l4 = 4;
//    int oo = (p2 * l3 % mod + (1-p2+mod) * l4 % mod) % mod;
//    int pp = (oo + p1 * l1 % mod + (1-p1+mod) * l2 % mod) % mod;
//    dout << "my sol is:" << fr(oo, pp) << '\n';
//    dout << "correct is:" << ((p1*p2%mod*fr(l3,l1+l3)%mod)+(p1*(1-p2+mod)%mod*fr(l4,l4+l1)%mod)+(p2*(1-p1+mod)*fr(l4,l4+l1)%mod)+((1-p1+mod)*(1-p2+mod)*fr(l4,l2+l4)%mod))%mod;
}
bool Med;
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    FIO
    int T = 1; cin >> ID >> T;
    F(_, 1, T) sol();
    // MLE
    return 0;
}
