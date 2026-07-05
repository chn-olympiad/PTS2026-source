#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;
const int N = 1e5;
int C, n, m;
vector<int> g[N + 5];

namespace A{
    int x;

    inline void init(){
        for(int i = 1; i <= n; ++ i) if(g[i].size() == n - 1){
            x = i;
            break;
        }
    }

    inline int rnk(int u, int v){ return u == v ? 1 : u == x || v == x ? 2 : 3; }

    inline int query(int s, int t, bool ox, bool oy, int r){
        if(s == t || !ox && !oy) return rnk(s, t) <= r;
        else if(!ox && oy){
            int res = 0;
            if(rnk(s, s) <= r) ++ res;
            if(rnk(s, t) <= r) ++ res;
            if(s != x && t != x && rnk(s, x) <= r) ++ res;
            return res;
        }
        else if(ox && !oy){
            int res = 0;
            if(rnk(s, t) <= r) ++ res;
            if(rnk(t, t) <= r) ++ res;
            if(s != x && t != x && rnk(x, t) <= r) ++ res;
            return res;
        }
        else{
            int res = 0;
            if(rnk(s, s) <= r) ++ res;
            if(rnk(s, t) <= r) ++ res;
            if(rnk(t, s) <= r) ++ res;
            if(rnk(t, t) <= r) ++ res;
            if(s != x && t != x){
                if(rnk(x, s) <= r) ++ res;
                if(rnk(x, t) <= r) ++ res;
                if(rnk(s, x) <= r) ++ res;
                if(rnk(t, x) <= r) ++ res;
                if(rnk(x, x) <= r) ++ res;
            }
            return res;
        }
    }
}

namespace S2{
    const int L = 20;
    int fa[N + 5][L + 5], dep[N + 5];

    void dfs(int u){
        for(int i = 1; i <= L; ++ i) fa[u][i] = fa[fa[u][i - 1]][i - 1];
        for(int v : g[u]) if(v != fa[u][0]){
            fa[v][0] = u;
            dep[v] = dep[u] + 1;
            dfs(v);
        }
    }

    inline int getlca(int u, int v){
        if(dep[u] < dep[v]) swap(u, v);
        for(int i = L; ~i; -- i) if(dep[u] - dep[v] >= (1 << i)) u = fa[u][i];
        if(u == v) return u;
        for(int i = L; ~i; -- i) if(fa[u][i] != fa[v][i]){
            u = fa[u][i];
            v = fa[v][i];
        }
        return fa[u][0];
    }

    inline void init(){
        memset(fa, 0, sizeof(fa));
        memset(dep, 0, sizeof(dep));
        dfs(dep[1] = 1);
    }

    inline int query(int s, int t, bool ox, bool oy, int r){
        if(!ox && !oy) return s == t;
        else if(!ox || !oy) return 1;
        else{
            int l = getlca(s, t);
            return dep[s] + dep[t] - (dep[l] << 1) + 1;
        }
    }
}

namespace BF{
    const int N = 500;
    int rk[N + 5][N + 5], fa[N + 5][N + 5], dep[N + 5][N + 5];
    bitset<N + 5> ve[N + 5][N + 5], vg[N + 5][N + 5], ee[N + 5][N + 5], gg[N + 5][N + 5];

    class AG{
        public:
            inline bool operator() (pii, pii) const;
    } ag;
    multiset<pii, AG> s[N + 5], st[N + 5][N + 5];

    class AE{
        public:
            inline bool operator() (pii, pii) const;
    } ae;

    inline bool AE::operator() (pii a, pii b) const{
        if(ve[a.first][a.second][b.second]) return ee[a.first][a.second][b.second];
        ve[a.first][a.second][b.second] = 1;
        if(st[a.first][a.second].size() != st[b.first][b.second].size()) return ee[a.first][a.second][b.second] = 0;
        else{
            for(auto i = st[a.first][a.second].begin(), j = st[b.first][b.second].begin(); i != st[a.first][a.second].end() && j != st[b.first][b.second].end(); ++ i, ++ j) if(!ae(*i, *j)) return ee[a.first][a.second][b.second] = 0;
            return ee[a.first][a.second][b.second] = 1;
        }
    }

    inline bool AG::operator() (pii a, pii b) const{
        if(vg[a.first][a.second][b.second]) return gg[a.first][a.second][b.second];
        vg[a.first][a.second][b.second] = 1;
        for(auto i = st[a.first][a.second].begin(), j = st[b.first][b.second].begin(); i != st[a.first][a.second].end() && j != st[b.first][b.second].end(); ++ i, ++ j) if(!ae(*i, *j)) return gg[a.first][a.second][b.second] = ag(*i, *j);
        return gg[a.first][a.second][b.second] = st[a.first][a.second].size() > st[b.first][b.second].size();
    }

    void dfs(int u, int r){
        #ifdef DEBUG
        //cout << "in  " << u << '\n';
        #endif // DEBUG
        for(int v : g[u]) if(v != fa[r][u]){
            fa[r][v] = u;
            dep[r][v] = dep[r][u] + 1;
            dfs(v, r);
            st[r][u].insert(make_pair(r, v));
        }
        s[r].insert(make_pair(r, u));
        #ifdef DEBUG
        //cout << "out " << u << ' ' << s[r].size() << '\n';
        #endif // DEBUG
    }

    inline void init(){
        memset(rk, 0, sizeof(rk));
        memset(fa, 0, sizeof(fa));
        memset(dep, 0, sizeof(dep));
        for(int r = 1; r <= n; ++ r){
            #ifdef DEBUG
            //cout << "r = " << r << '\n';
            #endif // DEBUG
            dep[r][r] = 1;
            dfs(r, r);
            auto i = s[r].begin();
            rk[r][i->second] = 1;
            int p = 2;
            ++ i;
            for(auto l = s[r].begin(); i != s[r].end(); l = i ++){
                rk[r][i->second] = ae(*l, *i) ? rk[r][l->second] : p;
                ++ p;
            }
        }
        #ifdef DEBUG
        for(int i = 1; i <= n; ++ i){
            for(int j = 1; j <= n; ++ j) cout << fa[i][j] << '|' << dep[i][j] << '|' << rk[i][j] << ' ';
            cout << '\n';
        }
        #endif // DEBUG
    }

    inline int _query(int r, int u, int v, int d){
        int t = 0;
        if(dep[r][u] < dep[r][v]) swap(u, v);
        #ifdef DEBUG
        cout << "root " << r << ' ' << u << ' ' << v << '\n';
        #endif // DEBUG
        for(; dep[r][u] > dep[r][v]; u = fa[r][u]) if(rk[r][u] <= d){
            ++ t;
            #ifdef DEBUG
            cout << "align " << r << ' ' << u << ' ' << rk[r][u] << '\n';
            #endif // DEBUG
        }
        if(u == v){
            if(rk[r][u] <= d){
                ++ t;
                #ifdef DEBUG
                cout << "bi    " << r << ' ' << u << ' ' << rk[r][u] << '\n';
                #endif // DEBUG
            }
            return t;
        }
        for(; u != v; u = fa[r][u], v = fa[r][v]){
            if(rk[r][u] <= d){
                ++ t;
                #ifdef DEBUG
                cout << "left  " << r << ' ' << u << ' ' << rk[r][u] << '\n';
                #endif // DEBUG
            }
            if(rk[r][v] <= d){
                ++ t;
                #ifdef DEBUG
                cout << "right " << r << ' ' << v << ' ' << rk[r][v] << '\n';
                #endif // DEBUG
            }
        }
        if(rk[r][u] <= d){
            ++ t;
            #ifdef DEBUG
            cout << "lca   " << r << ' ' << u << ' ' << rk[r][u] << '\n';
            #endif // DEBUG
        }
        return t;
    }

    inline int query(int s, int t, bool ox, bool oy, int r){
        if(ox){
            int u = s, v = t;
            int res = 0;
            if(dep[1][u] < dep[1][v]) swap(u, v);
            for(; dep[1][u] > dep[1][v]; u = fa[1][u]) res += _query(u, oy ? s : t, t, r);
            if(u == v){
                res += _query(u, oy ? s : t, t, r);
                return res;
            }
            for(; u != v; u = fa[1][u], v = fa[1][v]){
                res += _query(u, oy ? s : t, t, r);
                res += _query(v, oy ? s : t, t, r);
            }
            res += _query(u, oy ? s : t, t, r);
            return res;
        }
        else return _query(s, oy ? s : t, t, r);
    }
}

int main(){
    int u, v, ox, oy, r;
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin >> C >> n;
    for(int i = 1; i < n; ++ i){
        cin >> u >> v;
        g[u].emplace_back(v);
        g[v].emplace_back(u);
    }
    if(C == 1) A::init();
    else if(C == 2) S2::init();
    else BF::init();
    cin >> m;
    while(m --){
        cin >> u >> v >> ox >> oy >> r;
        if(C == 1) cout << A::query(u, v, ox, oy, r) << '\n';
        else if(C == 2) cout << S2::query(u, v, ox, oy, r) << '\n';
        else cout << BF::query(u, v, ox, oy, r) << '\n';
    }
}
