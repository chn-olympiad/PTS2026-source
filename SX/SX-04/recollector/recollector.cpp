#include <bits/stdc++.h>

using namespace std;
namespace my_std{
#define rp(i, a, b) for (int i = (a); i <= (b); ++i)
    void Ios(){ cin.tie(nullptr)->ios::sync_with_stdio(false); }
    void Fro(string __name){ if (__name != ""){ assert(freopen((__name + ".in").c_str(), "r", stdin)), assert(freopen((__name + ".out").c_str(), "w", stdout)); } }
#define cp(a, b) make_pair(a, b)
#define fi first
#define se second
    template <class A, class B> ostream &operator <<(ostream& ot, const pair<A,B> &a){ return ot << '(' << a.fi << ',' << a.se << ')'; }
#define vec vector
#define pb(...) emplace_back(__VA_ARGS__)
#define all(a) begin(a), end(a)
#define sz(a) ((int)((a).size()))
    template <class A> ostream &operator <<(ostream& ot, const vec<A> &a){ size_t count = 0; ot << '['; for (auto &inr : a){ ot << (count++ ? "," : "") << inr; } return ot << ']'; }
#ifdef Local
    template <class... Args> void OTT(Args... args){ size_t count = 0; ((cerr << (count++ ? "," : "") << args), ...); }
    #define dbg(...) cerr << " #: " << __LINE__ << " @: " << __func__ << " [", OTT(#__VA_ARGS__), cerr << "] = {", OTT(__VA_ARGS__), cerr << "}\n" 
#else
    #define dbg(...) void(0);
#endif
}using namespace my_std;

const int _n = 5e3, Mod = 998244353;
void upd(int &x, int y){
    x += y;
    if (x >= Mod) x -= Mod;
}
int ksm(int x, int y){
    int z = 1;
    while (y > 0){
        if (y & 1) z = (long long)z * x % Mod;
        x = (long long)x * x % Mod;
        y >>= 1;
    }
    return z;
}
int n; vec<int> G[_n + 3];
int sz[_n + 3];
int f[_n + 3][_n + 3];
int ans;
int g[23][_n + 3], h[_n + 3];
int inv[_n + 3];
void sol(int l, int r, int u, int d, int lim){
    if (l == r){
        int v = G[u][l - 1];
        int sum = 0;
        rp (i, 0, lim) if (g[d][i]){
            rp (j, 1, sz[v]) if (f[v][j]){
                int p = (long long)g[d][i] * f[v][j] % Mod * j % Mod * inv[i + j] % Mod;
                upd(f[u][j + 1], p);
                upd(sum, p);
                dbg(u, v, i, j, p);
            }
        }
        int det = (long long)(1 - sum + Mod) * sz[v] % Mod;
        upd(ans, det);
        return;
    }
    int mid = (l + r >> 1);
    int sum = 0;
    copy(g[d], g[d] + lim + 1, h);
    rp (t, mid + 1, r){
        int v = G[u][t - 1];
        rp (i, 0, lim + sum) if (h[i]){
            rp (j, 1, sz[v]) if (f[v][j]){
                int det = (long long)h[i] * f[v][j] % Mod;
                upd(g[d + 1][i + j], det);
            }
        }   
        sum += sz[v];
        if (t != r){
            copy(g[d + 1], g[d + 1] + lim + sum + 1, h);
            fill(g[d + 1], g[d + 1] + lim + sum + 1, 0);
        }
    }
    sol(l, mid, u, d + 1, lim + sum);
    fill(g[d + 1], g[d + 1] + lim + sum + 1, 0);
    sum = 0;
    copy(g[d], g[d] + lim + 1, h);
    rp (t, l, mid){
        int v = G[u][t - 1];
        rp (i, 0, lim + sum) if (h[i]){
            rp (j, 1, sz[v]) if (f[v][j]){
                int det = (long long)h[i] * f[v][j] % Mod;
                upd(g[d + 1][i + j], det);
            }
        }   
        sum += sz[v];
        if (t != mid){
            copy(g[d + 1], g[d + 1] + lim + sum + 1, h);
            fill(g[d + 1], g[d + 1] + lim + sum + 1, 0);
        }
    }
    sol(mid + 1, r, u, d + 1, lim + sum);
    fill(g[d + 1], g[d + 1] + lim + sum + 1, 0);    
}
void dfs(int u){
    sz[u] = 1;
    if (!sz(G[u])){
        f[u][1] = 1;
        return;
    }
    for (int v : G[u]){
        G[v].erase(find(all(G[v]), u));
        dfs(v), sz[u] += sz[v];
    }
    g[1][0] = 1;
    sol(1, sz(G[u]), u, 1, 0);
}

signed main(){
    Ios(), Fro("recollector");
    int C, Tn; cin >> C >> Tn;
    rp (T, 1, Tn){
        cin >> n;
        rp (i, 1, n) inv[i] = ksm(i, Mod - 2);
        dbg(n);
        rp (i, 1, n - 1){
            int u, v; cin >> u >> v, G[u].pb(v), G[v].pb(u);
        }
        ans = 0;
        dfs(1);
        rp (i, 1, n) dbg(i, vec<int>(f[i] + 1, f[i] + sz[i] + 1));
        cout << ans << '\n';
        // dbg((long long)((Mod + 1) / 2) * ((Mod + 1) / 2) % Mod);
        // dbg(3ll * ksm(10, Mod - 2) % Mod);
        // dbg(ksm(5, Mod - 2) % Mod);
        fill(G + 1, G + n + 1, vec<int>{});
        rp (i, 1, n) fill(f[i] + 1, f[i] + sz[i] + 1, 0);
    }
    // dbg(5ll * ((Mod + 1) / 2) % Mod);
    // dbg(5ll * 748683265 % Mod);
    // dbg(117ll * ksm(20, Mod- 2) % Mod);
}