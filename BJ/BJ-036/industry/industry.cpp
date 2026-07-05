#include <bits/stdc++.h>
using namespace std;
const int MAXNODE = 1e5 + 5;
vector<int> g[MAXNODE];
int n, m;
namespace sub1{
    int rt;
    int get(int x, int y){
        if (x == rt){
            return y == rt ? 1 : 2;
        }
        if (y == x){
            return 1;
        }else if (y == rt){
            return 2;
        }else{
            return 3;
        }
    }
    void solve(){
        for (int i = 1; i <= n; i++){
            if (g[i].size() == n - 1){
                rt = i;
            }
        }
        while (m--){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            vector<int> x, y;
            if (s == t){
                x.push_back(s), y.push_back(s);
            }else{
                if (ox){
                    x.push_back(s);
                    x.push_back(t);
                    if (s != rt && t != rt){
                        x.push_back(rt);
                    }
                }else{
                    x.push_back(s);
                }
                if (oy){
                    y.push_back(s);
                    y.push_back(t);
                    if (s != rt && t != rt){
                        y.push_back(rt);
                    }
                }else{
                    y.push_back(t);
                }
            }
            int cnt = 0;
            for (auto ux: x){
                for (auto uy: y){
                    cnt += get(ux, uy) <= r;
                }
            }
            cout << cnt << '\n';
        }   
    }
};
namespace sub2{
    const int MAXK = 18, MAXN = MAXNODE;
    int dfn[MAXN], dep[MAXN], fa[MAXN], tot;
    int node[MAXK][MAXN], log2_[MAXN];
    void dfs(int u){
        dfn[u] = ++tot;
        node[0][tot] = u;
        for (auto v: g[u]){
            if (v == fa[u]){
                continue;
            }
            fa[v] = u;
            dep[v] = dep[u] + 1;
            dfs(v);
        }
    }
    void init(){
        log2_[1] = 0;
        for (int i = 2; i <= n; i++){
            log2_[i] = log2_[i / 2] + 1;
        }
        for (int k = 1; k < MAXK; k++){
            for (int i = 1; i <= n - (1 << k) + 1; i++){
                node[k][i] = dep[node[k - 1][i]] < dep[node[k - 1][i + (1 << (k - 1))]] ? node[k - 1][i] : node[k - 1][i + (1 << (k - 1))];
            }
        }
    }
    int getLCA(int u, int v){
        if (u == v){
            return u;
        }
        int l = min(dfn[u], dfn[v]) + 1, r = max(dfn[u], dfn[v]), k = log2_[r - l + 1];
        return dep[node[k][l]] < dep[node[k][r - (1 << k) + 1]] ? fa[node[k][l]] : fa[node[k][r - (1 << k) + 1]];
    }
    void solve(){
        dfs(1);
        init();
        while (m--){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if (ox && oy){
                cout << dep[s] + dep[t] - 2 * dep[getLCA(s, t)] + 1 << '\n';
            }else if (!ox && !oy){
                cout << (s == t) << '\n';
            }else{
                cout << 1 << '\n';
            }
        }
    }
};
namespace sub3{
    const int MAXN = 2005;
    const __int128 MOD = 1234567891011121343;
    mt19937 rng(chrono::high_resolution_clock::now().time_since_epoch().count());
    __int128 base;
    vector<__int128> hsh[MAXN];
    vector<int> son[MAXN], vec[MAXN];
    int rk[MAXN][MAXN], cnt[MAXN][MAXN], fa[MAXN], len[MAXN];
    int dfn[MAXN], node[MAXN], siz[MAXN], nodeCnt;
    void dfs(int u){
        len[u] = 1;
        dfn[u] = ++nodeCnt;
        node[nodeCnt] = u;
        siz[u] = 1;
        for (auto v: g[u]){
            if (v == fa[u]){
                continue;
            }
            fa[v] = u;
            dfs(v);
            len[u] = max(len[u], len[v] + 1);
            siz[u] += siz[v];
        }
        vec[len[u]].push_back(u);
    }
    void init(int rt){
        base = rng() % (MOD - 1000) + 1000;
        nodeCnt = 0;
        for (int i = 1; i <= n; i++){
            fa[i] = 0;
            len[i] = 0;
            son[i].clear();
            vec[i].clear();
            hsh[i].clear();
        }
        dfs(rt);
        for (auto u: vec[1]){
            rk[rt][u] = 1;
        }
        int tot = 1;
        for (int i = 2; i <= n; i++){
            if (vec[i].empty()){
                break;
            }
            for (auto u: vec[i]){
                for (auto v: g[u]){
                    if (v != fa[u]){
                        son[u].push_back(rk[rt][v]);
                    }
                }
                // for (int j = dfn[u] + 1; j <= dfn[u] + siz[u] - 1; j++){
                //     son[u].push_back(rk[rt][node[j]]);
                // }
                sort(son[u].begin(), son[u].end(), [](int x, int y){return x > y;});
                hsh[u].resize(son[u].size());
                hsh[u][0] = son[u][0];
                for (int j = 1; j < son[u].size(); j++){
                    hsh[u][j] = (hsh[u][j - 1] * base + son[u][j]) % MOD;
                }
            }
            sort(vec[i].begin(), vec[i].end(), [&](int u, int v){
                int l = 0, r = min(hsh[u].size(), hsh[v].size()) - 1, res = -1;
                while (l <= r){
                    int mid = (l + r) >> 1;
                    if (hsh[u][mid] == hsh[v][mid]){
                        l = mid + 1;
                    }else{
                        res = mid;
                        r = mid - 1;
                    }
                }
                if (res == -1){
                    return hsh[u].size() < hsh[v].size();
                }else{
                    return son[u][res] < son[v][res];
                }
                // for (int i = 0; i < min(son[u].size(), son[v].size()); i++){
                //     if (son[u][i] != son[v][i]){
                //         return son[u][i] < son[v][i];
                //     }
                // }
                // return son[u].size() < son[v].size();
            });
            rk[rt][vec[i][0]] = ++tot;
            for (int j = 1; j < vec[i].size(); j++){
                if (son[vec[i][j]].size() == son[vec[i][j - 1]].size() && hsh[vec[i][j]].back() == hsh[vec[i][j - 1]].back()){
                    rk[rt][vec[i][j]] = tot;
                }else{
                    rk[rt][vec[i][j]] = ++tot;
                }
            }
        }
        for (int i = 1; i <= n; i++){
            // cout << rk[rt][i] << ' ';
            cnt[rt][rk[rt][i]]++;
        }
        // cout << '\n';
        for (int i = n; i >= 1; i--){
            cnt[rt][i] += cnt[rt][i + 1];
        }
    }
    void solve(){
        for (int i = 1; i <= n; i++){
            init(i);
        }
        while (m--){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            cout << ((1 + cnt[s][rk[s][t] + 1]) <= r) << '\n';
            // cout << (1 + cnt[s][rk[s][t] + 1]) << ' ' << r << '\n';
        }
    }
};
namespace sub4{
    const int MAXN = 1e5 + 5;
    const __int128 MOD = 1234567891011121343;
    mt19937 rng(chrono::high_resolution_clock::now().time_since_epoch().count());
    __int128 base;
    vector<__int128> hsh[MAXN];
    vector<int> son[MAXN], vec[MAXN];
    int rk[MAXN], cnt[MAXN], fa[MAXN], len[MAXN];
    int dfn[MAXN], node[MAXN], siz[MAXN], nodeCnt;
    int dep[MAXN];
    int dfs0(int u){
        int res = u;
        for (auto v: g[u]){
            if (v == fa[u]){
                continue;
            }
            fa[v] = u;
            dep[v] = dep[u] + 1;
            int tmp = dfs0(v);
            if (dep[tmp] > dep[res]){
                res = tmp;
            }
        }
        return res;
    }
    void dfs(int u){
        len[u] = 1;
        dfn[u] = ++nodeCnt;
        node[nodeCnt] = u;
        siz[u] = 1;
        for (auto v: g[u]){
            if (v == fa[u]){
                continue;
            }
            fa[v] = u;
            dfs(v);
            len[u] = max(len[u], len[v] + 1);
            siz[u] += siz[v];
        }
        vec[len[u]].push_back(u);
    }
    void init(int rt){
        base = rng() % (MOD - 1000) + 1000;
        nodeCnt = 0;
        for (int i = 1; i <= n; i++){
            fa[i] = 0;
            len[i] = 0;
            son[i].clear();
            vec[i].clear();
            hsh[i].clear();
        }
        dfs(rt);
        for (auto u: vec[1]){
            rk[u] = 1;
        }
        int tot = 1;
        for (int i = 2; i <= n; i++){
            if (vec[i].empty()){
                break;
            }
            for (auto u: vec[i]){
                for (auto v: g[u]){
                    if (v != fa[u]){
                        son[u].push_back(rk[v]);
                    }
                }
                sort(son[u].begin(), son[u].end(), [](int x, int y){return x > y;});
                hsh[u].resize(son[u].size());
                hsh[u][0] = son[u][0];
                for (int j = 1; j < son[u].size(); j++){
                    hsh[u][j] = (hsh[u][j - 1] * base + son[u][j]) % MOD;
                }
            }
            sort(vec[i].begin(), vec[i].end(), [&](int u, int v){
                int l = 0, r = min(hsh[u].size(), hsh[v].size()) - 1, res = -1;
                while (l <= r){
                    int mid = (l + r) >> 1;
                    if (hsh[u][mid] == hsh[v][mid]){
                        l = mid + 1;
                    }else{
                        res = mid;
                        r = mid - 1;
                    }
                }
                if (res == -1){
                    return hsh[u].size() < hsh[v].size();
                }else{
                    return son[u][res] < son[v][res];
                }
            });
            rk[vec[i][0]] = ++tot;
            for (int j = 1; j < vec[i].size(); j++){
                if (son[vec[i][j]].size() == son[vec[i][j - 1]].size() && hsh[vec[i][j]].back() == hsh[vec[i][j - 1]].back()){
                    rk[vec[i][j]] = tot;
                }else{
                    rk[vec[i][j]] = ++tot;
                }
            }
        }
        for (int i = 1; i <= n; i++){
            cnt[rk[i]]++;
        }
        for (int i = n; i >= 1; i--){
            cnt[i] += cnt[i + 1];
        }
    }
    void solve(){
        int u1 = 0, u2 = 0;
        dep[1] = 0;
        u1 = dfs0(1);
        memset(fa, 0, sizeof(fa));
        dep[u1] = 0;
        u2 = dfs0(u1);
        int rt = u2;
        for (int i = 1; i <= dep[u2] / 2; i++){
            rt = fa[rt];
        }
        bool flag = dep[u2] % 2 == 0;
        if (flag){
            memset(fa, 0, sizeof(fa));
            init(rt);
        }else{
            int tmp = fa[rt];
            memset(fa, 0, sizeof(fa));
            dfs(rt);
            fa[rt] = tmp;
        }
        while (m--){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if (!flag){
                cout << (s == t || t == fa[s]) << '\n';
            }else{
                if (s != rt){
                    cout << (s == t || t == fa[s]) << '\n';
                }else{
                    cout << ((1 + cnt[rk[t] + 1]) <= r) << '\n';
                }
            }
        }
    }
};
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int C;
    cin >> C;
    cin >> n;
    for (int i = 1; i < n; i++){
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    cin >> m;
    if (C <= 1){
        sub1::solve();
    }else if (C > 1 && C <= 2){
        sub2::solve();
    }else if (C >= 3 && C <= 4){
        sub4::solve();   
    }else if (C >= 5 && C <= 8){
        sub3::solve();
    }
    return 0;
}