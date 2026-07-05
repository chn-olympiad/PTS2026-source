#include <bits/stdc++.h>
using namespace std;
#define int long long
#define MAXN 100005
#define MAXK 17

bool St;

int cid, n, m; vector<int> e[MAXN]; int dep[MAXN], f[MAXK][MAXN];
void dfs(int x, int fa){
    // cerr << x << '\n';
    dep[x] = dep[f[0][x]=fa]+1; for (auto v: e[x]) if (v ^ fa) dfs(v, x);}

namespace sol1{  // A 4pts
    void sol(){
        int r(0); for (int i(1); i<=n; ++i) if (e[i].size() == n-1){r = i; break;} assert(r); dfs(r, 0);
        // cerr << "YYX\n";
        // cerr << m << ' ' << r << '\n';
        for (int s, t, ox, oy, k; m; --m){
            cin >> s >> t >> ox >> oy >> k;
            // if (m == 100000-16) cerr << s << ' ' << t << ' ' << ox << ' ' << oy << ' ' << k << '\n';
            vector<int> S;
            if (!ox) S.push_back(s);
            else{
                if (s == t) S.push_back(s);
                else{S.push_back(r); if (s ^ r) S.push_back(s); if (t ^ r) S.push_back(t);}
            }
            vector<int> T;
            if (!oy) T.push_back(t);
            else{
                if (s == t) T.push_back(s);
                else{T.push_back(r); if (s ^ r) T.push_back(s); if (t ^ r) T.push_back(t);}
            }
            int ans(0);
            // if (m == 100000-16) cerr << S[0] << ' ' << T[0] << '\n';
            for (auto i: S) for (auto j: T){
                int res; if (i == r) res = (j != r)+1; else res = j == i ? 1 : (j != r)+2; ans += res <= k;
            }
            cout << ans << '\n';
        }
    }
}
namespace sol2{  // r = 1 B 4pts
    int LCA(int x, int y){
        if (dep[x] > dep[y]) swap(x, y); for (int i(MAXK-1); ~i; --i) if (dep[x] <= dep[f[i][y]]) y = f[i][y];
        if (x == y) return x; for (int i(MAXK-1); ~i; --i) if (f[i][x] ^ f[i][y]) x = f[i][x], y = f[i][y]; return f[0][x];
    }
#define dist(x, y) (dep[x]+dep[y]-2*dep[LCA(x, y)])
    void sol(){
        dfs(1, 0); for (int j(1); j<MAXK; ++j) for (int i(1); i<=n; ++i) f[j][i] = f[j-1][f[j-1][i]];
        for (int s, t, ox, oy, k; m; --m){
            cin >> s >> t >> ox >> oy >> k;
            // if (m == 100000-1) cerr << s << ' ' << t << ' ' << ox << ' ' << oy << ' ' << k << '\n';
            cout << (ox && oy ? dist(s, t)+1 : (!ox && !oy ? s == t : 1)) << '\n';
        }
    }
}
namespace sol3{  // n,m <= 2000 ox=oy=0 B 16pts
typedef unsigned long long ull;
const int BASE(711);
const int MOD1(1e9+7);
const int MOD2(1e9+9);
    int hax[MAXN], hay[MAXN], pwx[MAXN], pwy[MAXN], dep[MAXN], fa[MAXN]; vector<int> g[MAXN];
    void dfs(int x, int f){dep[x] = dep[fa[x]=f]+1; for (auto v: e[x]) if (v ^ f) g[x].push_back(v), dfs(v, x);}
    bool cmp(int x, int y){  // x > y
        if (hax[x] == hax[y] && hay[x] == hay[y]) return 0;
        for (int i(0); i<min(g[x].size(), g[y].size()); ++i){
            if (hax[g[x][i]] != hax[g[y][i]] || hay[g[x][i]] != hay[g[y][i]]) return cmp(g[x][i], g[y][i]);
        }
        return g[x].size() > g[y].size();
    }
    void dfs2(int x){
        if (g[x].empty()){hax[x] = hay[x] = 1; return;} for (auto v: g[x]) dfs2(v); sort(g[x].begin(), g[x].end(), cmp);
        for (int i(0); i<g[x].size(); ++i) (hax[x] += hax[g[x][i]]*pwx[i+1]) %= MOD1;
        for (int i(0); i<g[x].size(); ++i) (hay[x] += hay[g[x][i]]*pwy[i+1]) %= MOD2;
    }
    vector<int> gt(int x, int y){
        vector<int> res; for (; x^y; x=fa[x]){if (dep[x] < dep[y]) swap(x, y); res.push_back(x);}
        res.push_back(x); return res;
    }
    void sol(){
        pwx[0] = pwy[0] = 1; for (int i(1); i<MAXN; ++i) pwx[i] = pwx[i-1]*BASE%MOD1, pwy[i] = pwy[i-1]*BASE%MOD2; dfs(1, 0);
        for (int s, t, ox, oy, k; m; --m){
            cin >> s >> t >> ox >> oy >> k; vector<int> S(ox ? gt(s, t) : vector<int>{s}), T(oy ? gt(s, t) : vector<int>{t});
            int ans(0);
            for (auto s: S) for (auto t: T){
                for (int i(1); i<=n; ++i) g[i].clear(), hax[i] = hay[i] = 0; dfs(s, 0); dfs2(s);
                int res(1); for (int i(1); i<=n; ++i) res += cmp(i, t); ans += res <= k;
            }
            cout << ans << '\n';
        }
    }
}

bool Ed;

signed main(){
    freopen("industry.in", "r", stdin); freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> cid >> n; for (int i(1), u, v; i<n; ++i) cin >> u >> v, e[u].push_back(v), e[v].push_back(u); cin >> m;
    if (cid == 1) sol1::sol(); else if (cid == 2) sol2::sol(); else sol3::sol();

    return 0;
}