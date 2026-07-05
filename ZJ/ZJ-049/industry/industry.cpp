#include <bits/stdc++.h>
using namespace std;
int c;
int n, m;
vector<int> e[100010];
namespace S1 {
    vector<int> c[20];
    vector<int> P; int id[20];
    void dfs(int u, int fa){
        c[u].clear();
        for (int v : e[u])if (v ^ fa)dfs(v, u), c[u].emplace_back(v), c[u].insert(c[u].end(), c[v].begin(), c[v].end());
        P.emplace_back(u);
        id[u] = P.size();
    }
    enum class order {
        less = -1,
        equal = 0,
        greater = 1
    };
    order operator - (order a){
        return (order)(-(int)a);
    }
    order o[20][20];
    int f[20][20];
    vector<int> ls;
    bool dfs2(int u, int fa, int v){
        ls.emplace_back(u);
        if (u == v)return 1;
        for (int vv : e[u])if (vv ^ fa){
            if (dfs2(vv, u, v))return 1;
        }
        ls.pop_back();
        return 0;
    }
    vector<int> gt(int u, int v){
        ls.clear();
        dfs2(u, 0, v);
        return ls;
    }
    void sol1(){
        for (int x = 1; x <= n; ++x){
            P.clear();
            dfs(x, 0);
            auto cmp = [](int u, int v){
                return o[u][v] == order::greater;
            };
            for (int u : P){
                sort(c[u].begin(), c[u].end(), cmp);
                for (int v : P)if (id[u] >= id[v]){
                    if (u == v)o[u][v] = order::equal;
                    else {
                        o[u][v] = [&]{
                            int p = c[u].size(), q = c[v].size();
                            int t = min(p, q);
                            for (int i = 0; i < t; ++i){
                                if (o[c[u][i]][c[v][i]] == order::less)return order::less;
                                if (o[c[u][i]][c[v][i]] == order::greater)return order::greater;
                            }
                            return p == q? order::equal : p < q? order::less : order::greater;
                        }();
                        o[v][u] = -o[u][v];
                    }
                }
            }
            for (int y = 1; y <= n; ++y){
                f[x][y] = 1;
                for (int z = 1; z <= n; ++z)f[x][y] += o[z][y] == order::greater;
            }
        }
        // for (int i = 1; i <= n; ++i, clog << endl)
        //     for (int j = 1; j <= n; ++j)clog << f[i][j] << " ";
        while (m--){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            vector<int> P = gt(s, t);
            vector<int> X = ox? P : vector<int>{s};
            vector<int> Y = oy? P : vector<int>{t};
            int rs = 0;
            for (int u : X)for (int v : Y)rs += f[u][v] <= r;
            cout << rs << "\n";
        }
        exit(0);
    }
}
namespace S2 {
    void sol2(){
        int x = find_if(e + 1, e + n + 1, [](const vector<int> &a){
            return a.size() == n - 1;
        }) - e;
        auto F = [&](int u, int v){
            if (u == v)return 1;
            if (u == x)return 2;
            if (v == x)return 2;
            return 3;
        };
        while (m--){
            auto gt = [&](int u, int v) -> vector<int> {
                if (u == v)return {u};
                if (u == x || v == x)return {u, v};
                return {u, x, v};
            };
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            vector<int> P = gt(s, t);
            vector<int> X = ox? P : vector<int>{s};
            vector<int> Y = oy? P : vector<int>{t};
            int rs = 0;
            for (int u : X)for (int v : Y)rs += F(u, v) <= r;
            cout << rs << "\n";
        }
        exit(0);
    }
}
namespace S3 {
    int f[20][100010], dep[100010];
    void dfs(int u, int fa){
        dep[u] = dep[fa] + 1;
        f[0][u] = fa;
        for (int v : e[u])if (v ^ fa)dfs(v, u);
    }
    int lca(int u, int v){
        if (dep[u] < dep[v])swap(u, v);
        for (int d = dep[u] - dep[v], i = 0; d >> i; ++i)
            if (d >> i & 1)u = f[i][u];
        if (u == v)return u;
        for (int i = __lg(n); ~i; --i)
            if (f[i][u] ^ f[i][v])u = f[i][u], v = f[i][v];
        return f[0][u];
    }
    void sol3(){
        dfs(1, 0);
        for (int i = 1; 1 << i <= n; ++i)
            for (int j = 1; j <= n; ++j)f[i][j] = f[i - 1][f[i - 1][j]];
        while (m--){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if (ox && oy)cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << "\n";
            else if (ox || oy)cout << 1 << "\n";
            else cout << 0 << "\n";
        }
        exit(0);
    }
}
int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    // freopen("industry9.in", "r", stdin);
    // freopen(".out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> c;
    cin >> n;
    for (int i = 1, u, v; i < n; ++i){
        cin >> u >> v;
        e[u].emplace_back(v);
        e[v].emplace_back(u);
    }
    cin >> m;
    if (n <= 10 && m <= 10)S1::sol1(); // 5,6  sam 11     8pts
    if (c == 1)S2::sol2(); // 1  sam 8      4pts
    if (c == 2)S3::sol3(); // 2  sam 9      4pts
    return 0;
} // g++ industry.cpp -o industry -std=gnu++14 -Wall -pedantic -O2 -static