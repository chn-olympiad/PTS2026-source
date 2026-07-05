#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;

int c, n, u, v, m, s, t, ox, oy, r, deg[N], f[N][20], dep[N];
vector<int> g[N];

vector<int> ch_flower(int s, int t, int p)
{
    if(s == p && t == p) return {s};
    else if(s == p || t == p) return {s, t};
    else return {s, p, t};
}

int query_flower(int x, int y, int p)
{
    if(x == y) return 1;
    if(x == p) // y != p
    {
        return 2;
    }
    else
    {
        if(y == p) return 2;
        else return 3;
    }
}

void dfs_r1(int u, int fa)
{
    f[u][0] = fa, dep[u] = dep[fa] + 1;
    for(int i = 1; i <= 19; i++)
        f[u][i] = f[f[u][i - 1]][i - 1];
    for(auto v : g[u])
    {
        if(v == fa) continue;
        dfs_r1(v, u);
    }
    return;
}

int LCA(int x, int y)
{
    if(dep[x] > dep[y]) swap(x, y);
    for(int i = 19; i >= 0; i--)
        if(dep[f[y][i]] >= dep[x]) y = f[y][i];
    if(x == y) return x;
    for(int i = 19; i >= 0; i--)
        if(f[x][i] != f[y][i]) x = f[x][i], y = f[y][i];
    return f[x][0];
}


int fs[N];
vector<int> vec[N];

inline int cms(int x, int y)
{
    if(x == y) return -1;
    // if(fs[x] != fs[y]) return fs[x] > fs[y];
    int sx = (int) vec[x].size() - 1;
    int sy = (int) vec[y].size() - 1;
    for(int i = 0; i <= min(sx, sy); i++)
    {
        int vr = cms(vec[x][i], vec[y][i]);
        if(vr != -1) return vr;
    }
    return (sx == sy ? -1 : (sx > sy));
}

inline bool cmp(int x, int y) // T[x] > T[y]
{
    if(cms(x, y) == 1) return 1;
    return 0;
}

void dfs(int u, int fa)
{
    fs[u] = 1;
    for(auto v : g[u])
    {
        if(v == fa) continue;
        dfs(v, u); fs[u] = max(fs[u], fs[v] + 1);
        vec[u].push_back(v);
    }
    sort(vec[u].begin(), vec[u].end(), cmp);
    return;
}

struct qm
{
    int y, r, id;
};

int res[N], siz[N];
vector<qm> qs[N];
vector<set<int> > vrs;

void dfs1(int u, int fa)
{
    fs[u] = 1, siz[u] = 1;
    for(auto v : g[u])
    {
        if(v == fa) continue;
        dfs1(v, u);
        fs[u] = max(fs[u], fs[v] + 1);
        siz[u] += siz[v];
        vec[u].push_back(v);
    }
    sort(vec[u].begin(), vec[u].end(), cmp);
    return;
}

long long alc = 0;
int mmh[N];
map<pair<int, int>, bool> mp;

void dfs2(int u, int fa)
{
    for(auto &qt : qs[u])
    {
        int y = qt.y, r = qt.r, id = qt.id;
        if(u == y) {res[id] = 1; continue;}


        if(r == 1) {res[id] = 0; continue;}
        if(!mp[{u, y}]) {res[id] = 0; continue;}
        if(vec[u].empty()) cout << "err\n";

        // cout << cms(vec[u][0], y) << '\n';

        if(cmp(vec[u][0], y)) {res[id] = 0; continue;}
        res[id] = 1;
    }
    for(auto v : g[u])
    {
        if(v == fa) continue;
        vector<int> tvu = vec[u], tvv = vec[v];
        vec[u].clear();
        for(auto p : tvu) if(p != v) vec[u].push_back(p);
        vec[v].push_back(u);
        sort(vec[v].begin(), vec[v].end(), cmp);
        dfs2(v, u);
        vec[u] = tvu, vec[v] = tvv;
    }
    return;
}

/*void dfs2(int u, int fa)
{
    for(auto &qt : qs[u])
    {
        int y = qt.y, r = qt.r, id = qt.id;
        if(r == 1) {res[id] = (u == y); continue;}
        if(!mp[{u, y}]) {res[id] = 0; continue;}
        if(cmp(vec[u][0], y)) {res[id] = 0; continue;}
        res[id] = 1;
    }

    multiset<int> st;
    for(auto v : g[u])
    {
        if(v == fa) continue;
        st.insert(fs[v]);
    }
    for(auto v : g[u])
    {
        if(v == fa) continue;
        st.erase(st.find(fs[v]));
        int tu = fs[u], tv = fs[v], su = siz[u], sv = siz[v];
        vector<int> tvu = vec[u], tvv = vec[v];
        vec[u].clear();
        for(auto p : tvu) if(p != v) vec[u].push_back(p);
        vec[v].push_back(u);
        sort(vec[v].begin(), vec[v].end(), cmp);
        vrs[fs[u]].erase(u), vrs[fs[v]].erase(v);
        siz[u] = n - siz[v];
        siz[v] = n;
        fs[u] = max(fs[fa], (st.empty() ? 0 : *--st.end())) + 1;
        fs[v] = max(fs[v], fs[u] + 1);
        vrs[fs[u]].insert(u), vrs[fs[v]].insert(v);

        dfs2(v, u);

        vec[u] = tvu, vec[v] = tvv;
        vrs[fs[u]].erase(u), vrs[fs[v]].erase(v);
        fs[u] = tu, fs[v] = tv;
        siz[u] = su, siz[v] = sv;
        vrs[fs[u]].insert(u), vrs[fs[v]].insert(v);
        st.insert(fs[v]);
    }
    return;
}*/

int main()
{
    ios :: sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c >> n;
    for(int i = 1; i < n; i++)
    {
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
        mp[{u, v}] = mp[{v, u}] = 1;
        deg[u]++, deg[v]++;
    }
    cin >> m;
    if(c == 1)
    {
        int p = -1;
        for(int i = 1; i <= n; i++)
            if(deg[i] == n - 1) p = i;
        if(p == -1) {cout << "err"; exit(1);}
        while(m--)
        {
            int ans = 0;
            cin >> s >> t >> ox >> oy >> r;
            vector<int> X = (ox == 0 ? (vector<int>) {s} : ch_flower(s, t, p));
            vector<int> Y = (oy == 0 ? (vector<int>) {t} : ch_flower(s, t, p));
            for(auto x : X)
            for(auto y : Y)
                ans += (query_flower(x, y, p) <= r);
            cout << ans << '\n';
        }
        return 0;
    }
    else if(c == 2)
    {
        dfs_r1(1, 0);
        while(m--)
        {
            cin >> s >> t >> ox >> oy >> r;
            if(ox == 0 && oy == 0) cout << (s == t) << '\n';
            else if(ox == 0 && oy == 1 || ox == 1 && oy == 0) cout << 1 << '\n';
            else cout << dep[s] + dep[t] - 2 * dep[LCA(s, t)] + 1 << '\n';
        }
    }
    else if(5 <= c && c <= 8) // ox == oy == 0 && n <= 2000
    {
        while(m--)
        {
            cin >> s >> t >> ox >> oy >> r;
            int x = s, y = t, ans = 1;
            for(int i = 1; i <= n; i++) vec[i].clear();
            dfs(x, 0);
            for(int i = 1; i <= n; i++)
                ans += cmp(i, y);
            cout << (ans <= r) << '\n';
        }
    }
    else // 3, 4
    {
        for(int i = 1; i <= m; i++)
        {
            cin >> s >> t >> ox >> oy >> r;
            qs[s].push_back({t, r, i});
        }

        dfs1(1, 0);

        dfs2(1, 0);
        for(int i = 1; i <= m; i++)
            cout << res[i] << '\n';
    }
    return 0;
}

