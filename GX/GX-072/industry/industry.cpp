#include<bits/stdc++.h>
using namespace std;
const int N = 1e5+5;
namespace Fairy{
    int n, m, len[N];
    vector<int> G[N], son[N];
    map<pair<int, int>, int> mp;
    struct node{
        int t, r, id;
        node(int a, int b, int c) : t(a), r(b), id(c) {}
    };
    vector<node> q[N];
    int ans[N];
    int cmp(int x, int y){
        if (x == y) return 2;
        auto tmp = make_pair(x, y);
        if (len[x] > len[y]) return mp[tmp] = 3;
        if (len[x] < len[y]) return mp[tmp] = 1;
        if (mp[tmp]) return mp[tmp];
        if (mp[{y, x}]){
            int t = mp[{y, x}];
            if (t & 1) return mp[tmp] = (t ^ 2);
            return mp[tmp] = 2;
        }
        if (!son[x].size() && !son[y].size()) return mp[tmp] = 2;
        if (!son[y].size()) return mp[tmp] = 3;
        if (!son[x].size()) return mp[tmp] = 1;
        for (int i = 0;i < son[x].size() && i < son[y].size();i++){
            int t = cmp(son[x][i], son[y][i]);
            if (t & 1) return mp[tmp] = t;
        }
        if (son[x].size() == son[y].size()) return mp[tmp] = 2;
        return mp[tmp] = (son[x].size() > son[y].size() ? 3 : 1);
    }
    void dfs(int u, int fa){
        for (int v : G[u]){
            if (v == fa) continue;
            son[u].emplace_back(v);
            len[u] = max(len[u], len[v] + 1);
            dfs(v, u);
        }
        sort(son[u].begin(), son[u].end(), [](int x, int y){return cmp(x, y) == 3;});
    }
    void Kuankuan(){
        cin >> n;
        for (int i = 1;i < n;i++){
            int u, v;
            cin >> u >> v;
            G[u].emplace_back(v);
            G[v].emplace_back(u);
        }
        cin >> m;
        for (int i = 1;i <= m;i++){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            q[s].emplace_back(t, r, i);
        }
        for (int rt = 1;rt <= n;rt++){
            mp.clear();
            for (int i = 1;i <= n;i++) son[i].clear(), len[i] = 0;
            dfs(rt, 0);
            for (auto [t, r, id] : q[rt]){
                int c = 0;
                for (int i = 1;i <= n;i++) c += (cmp(i, t) == 3);
                ++c;
                if (c <= r) ans[id] = 1;
            }
        }
        for (int i = 1;i <= m;i++) cout << ans[i] << '\n';
    }
}
namespace AHPKN{
    int n, m;
    vector<int> G[N];
    int fa[20][N], dis[N];
    void dfs(int u, int f){
        dis[u] = dis[f] + 1;
        fa[0][u] = f;
        for (int i = 1;i < 20;i++) fa[i][u] = fa[i - 1][fa[i - 1][u]];
        for (int v : G[u]) if (v != f) dfs(v, u);
    }
    int qlca(int u, int v){
        if (dis[u] < dis[v]) swap(u, v);
        for (int i = 19;~i;i--) if (dis[fa[i][u]] >= dis[v]) u = fa[i][u];
        if (u == v) return u;
        for (int i = 19;~i;i--) if (fa[i][u] != fa[i][v]) u = fa[i][u], v = fa[i][v];
        return fa[0][u];
    }
    void cjwsolkkk(){
        cin >> n;
        for (int i = 1;i < n;i++){
            int u, v;
            cin >> u >> v;
            G[u].emplace_back(v);
            G[v].emplace_back(u);
        }
        dfs(1, 0);
        cin >> m;
        while (m--){
            int s, t, o1, o2, r;
            cin >> s >> t >> o1 >> o2 >> r;
            if (o1 && o2){
                int tmp = qlca(s, t);
                cout << dis[s] + dis[t] - dis[tmp] - dis[fa[0][tmp]] << '\n';
            }
            else if (o1 || o2) cout << 1 << '\n';
            else cout << (s == t) << '\n';
        }
    }
}
namespace xiangliang{
    int n, rt, m;
    vector<int> G[N];
    int f(int x, int y){
        if (x == y) return 1;
        if (x == rt) return 2;
        if (y == rt) return 2;
        return 3;
    }
    void awa(){
        cin >> n;
        for (int i = 1;i < n;i++){
            int u, v;
            cin >> u >> v;
            G[u].emplace_back(v);
            G[v].emplace_back(u);
        }
        for (int i = 1;i <= n;i++){
            if (G[i].size() == n - 1){
                rt = i;
                break;
            }
        }
        cin >> m;
        while (m--){
            int s, t, o1, o2, r;
            cin >> s >> t >> o1 >> o2 >> r;
            vector<int> x, y;
            if (o1){
                x.emplace_back(rt);
                if (s != rt) x.emplace_back(s);
                if (t != rt) x.emplace_back(t);
            }
            else x.emplace_back(s);
            if (o2){
                y.emplace_back(rt);
                if (s != rt) y.emplace_back(s);
                if (t != rt) y.emplace_back(t);
            }
            else y.emplace_back(t);
            int ans = 0;
            for (int i : x){
                for (int j : y){
                    if (f(i, j) <= r) ++ans;
                }
            }
            cout << ans << '\n';
        }
    }
}
signed main(){
    cin.tie(0)->sync_with_stdio(false);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int c;
    cin >> c;
    if (!c) xiangliang::awa();
    else if (c == 1) xiangliang::awa();
    else if (c == 2) AHPKN::cjwsolkkk();
    else if (5 <= c && c <= 6) Fairy::Kuankuan();
    return 0;
}