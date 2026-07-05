#include <bits/stdc++.h>
using namespace std;

namespace solution {
    const int N = 1e5 + 5, M = 1005;
    std::basic_string<int> G[N];
    int c, n, q;
    struct Val {
        std::multiset<Val, std::greater<Val>> S;
        Val() = default;
        void insert(const Val& x){ S.insert(x); }
        void extend(const Val& x){ insert(x); for(const Val& _ : x.S) insert(_); }
        int size() const { return S.size(); }
        bool operator==(const Val& other) const {
            if(size() != other.size()) return false;
            return std::equal(S.begin(), S.end(), other.S.begin());
        }
        bool operator!=(const Val& other) const { return !(*this == other); }
        bool operator<(const Val& other) const {
            int bd = std::min(size(), other.size());
            auto it1 = S.begin(), it2 = other.S.begin();
            for(int i = 0; i < bd; i++) if(!(*it1 == *it2)) return *it1 < *it2;
            return size() < other.size();
        }
        bool operator>(const Val& other) const { return other < *this; }
        std::string to_string(){
            if(S.empty()) return ":";
            std::string res = "{";
            for(auto _ : S) res += _.to_string(), res += ",";
            res.back() = '}';
            return res;
        }
    } s[M], t[M];
    std::vector<int> path[M][M];
    int rk[M][M];
    void dfs(int u, int fa, int rt){
        path[rt][u] = path[rt][fa], path[rt][u].push_back(u);
        for(int v : G[u]) if(v != fa) dfs(v, u, rt), s[u].extend(s[v]);
    }
    // int dep[N], father[N], top[N], siz[N], son[N];
    // void dfs1(int u, int fa){
    //     dep[u] = dep[fa] + 1, father[u] = fa, siz[u] = 1;
    //     for(int v : G[u]) if(v != fa){
    //         dfs1(v, u);
    //         siz[u] += siz[v]; if(siz[son[u]] > siz[v]) son[u] = v;
    //     }
    // }
    // void dfs2(int u, int fa){
    //     if(son[u]) top[son[u]] = top[u], dfs2(son[u], u);
    //     for(int v : G[u]) if(v != fa && v != son[u]) top[v] = v, dfs2(v, u);
    // }
    // int lca(int u, int v){
    //     while(top[u] != top[v]){
    //         if(dep[top[u]] < dep[top[v]]) std::swap(u, v);
    //         u = father[top[u]];
    //     }
    //     return dep[u] < dep[v] ? u : v;
    // }
    void solve(){
        cin >> c >> n;
        for(int i = 1, u, v; i < n; i++) cin >> u >> v, G[u] += v, G[v] += u;
        cin >> q;
        if(c == 1){
            int rt = 0;
            for(int i = 1; i <= n; i++) if(G[i].size() == n - 1) rt = i;
            auto f = [&](int x, int y){
                if(x == rt) return y == rt ? 1 : 2;
                else return y == x ? 1 : (y == rt ? 2 : 3);
            };
            auto path = [&](int x, int y) -> std::vector<int> {
                if(x == y) return {x};
                if(x == rt || y == rt) return {x, y};
                return {x, rt, y};
            };
            while(q--){
                int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
                auto X = ox ? path(s, t) : std::vector<int>{s};
                auto Y = oy ? path(s, t) : std::vector<int>{t};
                int cnt = 0;
                for(int i : X) for(int j : Y) if(f(i, j) <= r) cnt++;
                std::cout << cnt << '\n';
            }
        }
        else{
            for(int i = 1; i <= n; i++){
                dfs(i, 0, i);
                std::copy(s + 1, s + n + 1, t + 1);
                std::sort(t + 1, t + n + 1);
                for(int j = 1; j <= n; j++) rk[i][j] = n - (std::upper_bound(t + 1, t + n + 1, s[j]) - t - 1) + 1;
                for(int j = 1; j <= n; j++) s[j].S.clear(), t[j].S.clear();
            }
            while(q--){
                int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
                auto X = ox ? path[s][t] : std::vector<int>{s};
                auto Y = oy ? path[s][t] : std::vector<int>{t};
                int cnt = 0;
                for(int i : X) for(int j : Y) if(rk[i][j] <= r) cnt++;
                std::cout << cnt << '\n';
            }
        }
    }
}

signed main(){
    #ifndef LOCAL
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    #endif
    std::ios::sync_with_stdio(false), std::cin.tie(nullptr);
    solution::solve();
    return 0;
}

// Written by xiezheyuan
