#include <bits/stdc++.h>
using namespace std;
constexpr unsigned M = 998244353;
struct mod {
    unsigned val;
};
constexpr mod operator + (mod a, mod b){
    a.val += b.val;
    if (a.val >= M)a.val -= M;
    return a;
}
constexpr mod operator - (mod a, mod b){
    if (a.val < b.val)a.val += M;
    a.val -= b.val;
    return a;
}
constexpr mod operator * (mod a, mod b){
    a.val = 1ull * a.val * b.val % M;
    return a;
}
constexpr mod& operator += (mod &a, mod b){
    return a = a + b;
}
constexpr mod& operator -= (mod &a, mod b){
    return a = a - b;
}
constexpr mod& operator *= (mod &a, mod b){
    return a = a * b;
}
constexpr mod mkmod(int x){
    x %= M;
    return {x < 0? x + M : x};
}
constexpr mod operator - (mod a){
    if (a.val)a.val = M - a.val;
    return a;
}
constexpr mod fam(mod a, mod b, mod c){ // a + b * c
    a.val = (a.val + 1ull * b.val * c.val) % M;
    return a;
}
ostream &operator << (ostream &os, mod x){
    return os << x.val;
}
int c;
int n;
vector<int> e[5010];
// namespace S1 {
//     mod f[510][510]; // f_{u,l} : subt u, length = l, p
//     mod iv[510];
//     int mxl[510];
//     int fa[510];
//     mod w[510];
//     void dfs(int u, int fa){
//         S1::fa[u] = fa;
//         if (fa)e[u].erase(find(e[u].begin(), e[u].end(), fa));
//         mxl[u] = 1;
//         if (e[u].empty()){
//             f[u][1] = mkmod(1);
//             return;
//         }
//         for (int v : e[u])dfs(v, u);
//         static mod g[510][510]; // g_{s,l} : sum = s, chosen = l
//         int sm = 0, mx = 0;
//         g[0][0] = mkmod(1);
//         for (int v : e[u]){
//             static mod p[510][510];
//             for (int s = 0; s <= sm; ++s)
//                 copy_n(g[s], mx + 1, p[s]);
//             for (int s = 0; s <= sm + mxl[v]; ++s)
//                 fill_n(g[s], max(mx, mxl[v]) + 1, mod());
//             for (int s = 0; s <= sm; ++s)
//                 for (int l = 0; l <= mx; ++l)
//                     for (int L = 1; L <= mxl[v]; ++L){
//                         g[s + L][l] += p[s][l] * f[v][L] * mkmod(s) * iv[s + L];
//                         g[s + L][L] += p[s][l] * f[v][L] * mkmod(L) * iv[s + L];
//                     }
//             sm += mxl[v];
//             mxl[u] = max(mxl[u], mxl[v] + 1);
//             mx = max(mx, mxl[v]);
//         }
//         static mod pr[510][510], sf[510][510];
//         static int psl[510], ssl[510];
//         auto rev = [&](vector<int> V){
//             reverse(V.begin(), V.end());
//             return move(V);
//         };
//         int p = 0;
//         for (int v : e[u]){
//             if (p){
//                 psl[v] = psl[p] + mxl[p];
//                 fill_n(pr[v], psl[v] + 1, mod());
//                 for (int i = 0; i <= psl[p]; ++i)
//                     for (int j = 0; j <= mxl[p]; ++j)
//                         pr[v][i + j] += pr[p][i] * f[p][j];
//             } else pr[v][0] = mkmod(1), psl[v] = 0;
//             p = v;
//         }
//         p = 0;
//         for (int v : rev(e[u])){
//             if (p){
//                 ssl[v] = ssl[p] + mxl[p];
//                 fill_n(sf[v], ssl[v] + 1, mod());
//                 for (int i = 0; i <= ssl[p]; ++i)
//                     for (int j = 0; j <= mxl[p]; ++j)
//                         sf[v][i + j] += sf[p][i] * f[p][j];
//             } else sf[v][0] = mkmod(1), ssl[v] = 0;
//             p = v;
//         }
//         for (int v : e[u]){
//             w[v] = mkmod(0);
//             for (int p = 0; p <= psl[v]; ++p)
//                 for (int c = 1; c <= mxl[v]; ++c)
//                     for (int s = 0; s <= ssl[v]; ++s)
//                         w[v] += pr[v][p] * sf[v][s] * f[v][c] * mkmod(c) * iv[p + c + s];
//         }
//         fill_n(f[u], mxl[u] + 1, mod());
//         for (int s = 0; s <= sm; ++s)
//             for (int l = 0; l <= mx; ++l)
//                 f[u][l + 1] += g[s][l];
//     }
//     void sol1(){
//         iv[1] = mkmod(1);
//         for (int i = 2; i <= n; ++i)iv[i] = iv[M % i] * -mkmod(M / i);
//         dfs(1, 0);
//         mod rs = mkmod(0);
//         for (int u = 1; u <= n; ++u){
//             for (int v = u; v > 1; v = fa[v])rs += mkmod(1) - w[v];
//         }
//         cout << rs << "\n";
//     }
// }
// namespace S2 {
//     mod iv[1510];
//     mod f[510][510]; // f_{u,l} : subt u, length = l, p
//     int mxl[510];
//     int fa[1510];
//     mod w[510];
//     void dfs(int u, int fa){
//         S2::fa[u] = fa; if (fa)e[u].erase(find(e[u].begin(), e[u].end(), fa));
//         if (e[u].empty()){
//             mxl[u] = 1;
//             f[u][1] = mkmod(1);
//             return;
//         }
//         for (int v : e[u])dfs(v, u);
//         {
//             static mod g[510][510]; // g_{l,s} : sum = s, chosen = l, *s
//             int fi = e[u][0];
//             for (int s = 1; s <= mxl[fi]; ++s)fill_n(g[s], mxl[fi] + 1, mod());
//             for (int L = 1; L <= mxl[fi]; ++L)g[L][L] = f[fi][L] * mkmod(L);
//             mxl[u] = mxl[fi] + 1;
//             int sm = mxl[fi], mx = mxl[fi];
//             for (int v : e[u])if (v != fi){
//                 static mod p[510][510];
//                 for (int s = 1; s <= mx; ++s)
//                     copy_n(g[s], sm + 1, p[s]);
//                 for (int s = 1; s <= max(mx, mxl[v]); ++s)
//                     fill_n(g[s], sm + mxl[v] + 1, mod());
//                 for (int s = 1; s <= sm; ++s)
//                     for (int l = 1; l <= mx; ++l)
//                         for (int L = 1; L <= mxl[v]; ++L)
//                             g[l][s + L] += p[l][s] * f[v][L];
//                 for (int s = 1; s <= sm; ++s)
//                     for (int l = 1; l <= mx; ++l)
//                         for (int L = 1; L <= mxl[v]; ++L)
//                             g[L][s + L] += p[l][s] * f[v][L] * mkmod(L) * iv[s];
//                 sm += mxl[v];
//                 mxl[u] = max(mxl[u], mxl[v] + 1);
//                 mx = max(mx, mxl[v]);
//             }
//             f[u][1] = mod();
//             for (int l = 1; l <= mx; ++l)
//                 f[u][l + 1] = inner_product(g[l] + 1, g[l] + sm + 1, iv + 1, mod());
//         }
//         static mod pr[510][510], sf[510][510];
//         static int psl[510], ssl[510];
//         auto rev = [&](vector<int> V){
//             reverse(V.begin(), V.end());
//             return move(V);
//         };
//         int p = 0;
//         for (int v : e[u]){
//             if (p){
//                 psl[v] = psl[p] + mxl[p];
//                 fill_n(pr[v], psl[v] + 1, mod());
//                 for (int i = 0; i <= psl[p]; ++i)
//                     for (int j = 1; j <= mxl[p]; ++j)
//                         pr[v][i + j] += pr[p][i] * f[p][j];
//             } else pr[v][0] = mkmod(1), psl[v] = 0;
//             p = v;
//         }
//         p = 0;
//         for (int v : rev(e[u])){
//             if (p){
//                 ssl[v] = ssl[p] + mxl[p];
//                 fill_n(sf[v], ssl[v] + 1, mod());
//                 for (int i = 0; i <= ssl[p]; ++i)
//                     for (int j = 1; j <= mxl[p]; ++j)
//                         sf[v][i + j] += sf[p][i] * f[p][j];
//             } else sf[v][0] = mkmod(1), ssl[v] = 0;
//             p = v;
//         }
//         for (int v : e[u]){
//             w[v] = mkmod(0);
//             for (int p = 0; p <= psl[v]; ++p)
//                 for (int c = 1; c <= mxl[v]; ++c)
//                     for (int s = 0; s <= ssl[v]; ++s)
//                         w[v] += pr[v][p] * sf[v][s] * f[v][c] * mkmod(c) * iv[p + c + s];
//         }
//     }
//     void sol2(){
//         iv[1] = mkmod(1);
//         for (int i = 2; i <= n; ++i)iv[i] = iv[M % i] * -mkmod(M / i);
//         dfs(1, 0);
//         mod rs = mkmod(0);
//         for (int u = 1; u <= n; ++u){
//             for (int v = u; v > 1; v = fa[v])rs += mkmod(1) - w[v];
//         }
//         cout << rs << "\n";
//     }
// }
namespace S3 {
    // int rv[10010];

    // void mul(mod *a, mod *b, mod *c, int n, int m){
    //     ;
    // }
    mod iv[5010];
    int sz[5010], mxl[5010];
    mod f[5010][5010]; // f_{u,l} : subt u, length = l, p
    mod w[5010];
    void dfs(int u, int fa){
        sz[u] = 1;
        if (fa)e[u].erase(find(e[u].begin(), e[u].end(), fa));
        mxl[u] = 1;
        if (e[u].empty()){
            f[u][1] = mkmod(1);
            return;
        }
        if (e[u].size() == 1){
            int v = e[u][0];
            dfs(v, u);
            sz[u] = sz[v] + 1;
            mxl[u] = mxl[v] + 1;
            w[v] = mkmod(1);
            copy_n(f[v], mxl[v] + 1, f[u] + 1);
            return;
        }
        for (int v : e[u])dfs(v, u), sz[u] += sz[v];
        sort(e[u].begin(), e[u].end(), [](int u, int v){return mxl[u] < mxl[v];});
        static mod g[5010][5010]; // g_{l,s} : sum = s, chosen = l
        int sm = 0, mx = 0;
        g[0][0] = mkmod(1);
        for (int v : e[u]){
            static mod p[5010][5010];
            for (int s = 0; s <= mx; ++s)copy_n(g[s], sm + 1, p[s]);
            for (int s = 0; s <= max(mx, mxl[v]); ++s)fill_n(g[s], sm + mxl[v] + 1, mod());
            for (int l = 0; l <= mx; ++l)
                for (int s = 0; s <= sm; ++s){
                    const mod X = p[l][s] * mkmod(s);
                    for (int L = 1; L <= mxl[v]; ++L)
                        g[l][s + L] = fam(g[l][s + L], f[v][L], X);
                }
            static mod psm[5010]; fill_n(psm, sm + 1, mod());
            for (int l = 0; l <= mx; ++l)
                for (int s = 0; s <= sm; ++s)psm[s] += p[l][s];
            for (int L = 1; L <= mxl[v]; ++L){
                const mod X = f[v][L] * mkmod(L);
                for (int s = 0; s <= sm; ++s)
                    g[L][s + L] = fam(g[L][s + L], psm[s], X);
            }
            sm += mxl[v];
            mxl[u] = max(mxl[u], mxl[v] + 1);
            mx = max(mx, mxl[v]);
            for (int i = 1; i <= mx; ++i)
                for (int j = 1; j <= sm; ++j)g[i][j] *= iv[j];
        }
        f[u][1] = mod();
        for (int l = 0; l <= mx; ++l)f[u][l + 1] = accumulate(g[l], g[l] + sm + 1, mod());
        static auto &sf = g; // reuse
        static int psl[5010], ssl[5010];
        auto rev = [&](vector<int> V){reverse(V.begin(), V.end());return move(V);};
        int p = 0;
        for (int v : rev(e[u])){ // O(n^2)
            if (p){
                ssl[v] = ssl[p] + mxl[p];
                fill_n(sf[v], ssl[v] + 1, mod());
                for (int i = 0; i <= ssl[p]; ++i)
                    for (int j = 0; j <= mxl[p]; ++j)sf[v][i + j] += sf[p][i] * f[p][j];
            } else sf[v][0] = mkmod(1), ssl[v] = 0;
            p = v;
        }
        static mod pr[2][5010];  int tt = 0;
        p = 0;
        for (int v : e[u]){
            ++tt;
            auto &crp = pr[tt & 1], &prp = pr[(tt - 1) & 1];
            if (p){
                psl[v] = psl[p] + mxl[p];
                fill_n(crp, psl[v] + 1, mod());
                for (int i = 0; i <= psl[p]; ++i)
                    for (int j = 0; j <= mxl[p]; ++j)crp[i + j] += prp[i] * f[p][j];
            } else crp[0] = mkmod(1), psl[v] = 0;
            p = v;

            w[v] = mkmod(0);
            static mod tp[5010];
            fill_n(tp, psl[v] + mxl[v] + 1, mod());
            for (int c = 1; c <= mxl[v]; ++c){ // O(n^2)
                const mod X = f[v][c] * mkmod(c);
                for (int p = 0; p <= psl[v]; ++p)
                    tp[p + c] = fam(tp[p + c], crp[p], X);
            }
            for (int pc = 0; pc <= psl[v] + mxl[v]; ++pc){ // O(n^3) star
                mod SS = mkmod(0);
                for (int s = 0; s <= ssl[v]; ++s)
                    SS = fam(SS, sf[v][s], iv[pc + s]);
                w[v] = fam(w[v], SS, tp[pc]);
            }
        }
    }
    void sol3(){
        iv[1] = mkmod(1);
        for (int i = 2; i <= n; ++i)iv[i] = iv[M % i] * -mkmod(M / i);
        dfs(1, 0);
        mod rs = mkmod(0);
        for (int u = 2; u <= n; ++u)rs += (mkmod(1) - w[u]) * mkmod(sz[u]);
        cout << rs << "\n";
    }
}
// namespace S4 {
//     mod iv[1510];
//     int mxl[1510], sz[1510];
//     vector<int> Cl[1510]; int Ct[1510];
//     void dfs(int u, int fa){
//         if (fa)e[u].erase(find(e[u].begin(), e[u].end(), fa));
//         sz[u] = 1; mxl[u] = 1;
//         for (int v : e[u])dfs(v, u), sz[u] += sz[v], mxl[u] = max(mxl[u], mxl[v] + 1);
//         sort(e[u].begin(), e[u].end(), [](int u, int v){return mxl[u] < mxl[v];});
//         Cl[u].clear();
//         if (e[u].empty())Cl[u].emplace_back(1);
//         else for (int v : e[u])Cl[u].emplace_back(mxl[v] + 1);
//         sort(Cl[u].begin(), Cl[u].end());
//         Cl[u].erase(unique(Cl[u].begin(), Cl[u].end()), Cl[u].end());
//         Ct[u] = Cl[u].size();
//     }
//     vector<mod> f[1510]; // f_{u,i} : P of chosen length = i
//     mod w[1510]; // P of chosen fedge of u
//     void cal(int u){
//         f[u].resize(Ct[u]);
//         if (e[u].empty()){
//             f[u][0] = mkmod(1);
//             return;
//         }
//         static int fi[1510];
//         for (int v : e[u])fi[v] = lower_bound(Cl[u].begin(), Cl[u].end(), mxl[v] + 1) - Cl[u].begin();
//         static vector<mod> g[1510];
//         int sm = 0, mx = 0;
//         g[0].resize(1); g[0][0] = 1;
//         ;
//     }
//     void sol4(){
//         iv[1] = mkmod(1);
//         for (int i = 2; i <= n; ++i)iv[i] = iv[M % i] * -mkmod(M / i);
//         dfs(1, 0);
//         cal(1);
//         mod rs = mkmod(0);
//         for (int u = 2; u <= n; ++u)rs += (mkmod(1) - w[u]) * mkmod(sz[u]);
//         cout << rs << "\n";
//     }
// }
// namespace S5 {
//     void sol5(){
//         ;
//     }
// }
void work(){
    cin >> n;
    for (int i = 1; i <= n; ++i)e[i].clear();
    for (int i = 1, u, v; i < n; ++i){
        cin >> u >> v;
        e[u].emplace_back(v);
        e[v].emplace_back(u);
    }
    // if (n <= 500 || c <= 10)return S1::sol1(); // 1~10 : 40pts
    // if (11 <= c && c <= 12)return S5::sol5();
    S3::sol3(); // 48 pts ~ 64pts
    // if (n <= 1500)return S4::sol4();
    // return S3::sol3();
}
int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    // freopen("recollector.in", "r", stdin);
    // freopen(".out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t;
    cin >> c >> t;
    while (t--)work();
    return 0;
} // g++ recollector.cpp -o recollector -std=gnu++14 -O2 -static