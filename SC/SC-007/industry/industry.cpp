#include<bits/stdc++.h>
using namespace std;
typedef long long lld;
#define fup(i, bg, ed) for(int i = (bg); i <= (ed); i++)
#define fdn(i, bg, ed) for(int i = (bg); i >= (ed); i--)
#define mms(f, x) memset(f, x, sizeof f)

const int N = 1e5+10;
int cid, n, m;
vector<int> e[N];
int dfn[N], pdfn, st[N][20];
int dist[N], deg[N];

int cmp(int i, int j) {
    return dfn[i] < dfn[j] ? i : j;
}
int lca(int u, int v) {
    if(u == v) return u;
    if((u = dfn[u]) > (v = dfn[v])) swap(u, v);
    ++u;
    int k = __lg(v-u+1);
    return cmp(st[u][k], st[v-(1<<k)+1][k]);
}
void dfs(int u, int fa) {
    dist[u] = dist[fa] + 1;
    dfn[u] = ++pdfn;
    st[pdfn][0] = fa;
    for(int v : e[u]) if(v != fa) dfs(v, u);
}
int dis(int u, int v) {
    return dist[u] + dist[v] - 2 * dist[lca(u, v)] + 1;
}

namespace SolBF {
    const int N = 2e3+10;
    // string ans[N][N];
    int rk[N][N], arr[N], id[N], pid;
    int fa[N], deg[N];
    map<vector<int>, int> mp;
    void dfs(int u, int fa, int rt) {
        SolBF::fa[u] = fa;
        // vector<string> str;
        for(int v : e[u]) if(v != fa) {
            dfs(v, u, rt);
            ++deg[u];
            // str.emplace_back(ans[rt][v]);
        }
        // sort(str.begin(), str.end(), greater<>());
        // ans[rt][u] = ")";
        // for(auto x : str) ans[rt][u] += x;
        // ans[rt][u] += "(";
    }
    void build(int rt) {
        mms(deg, 0); pid = 0;
        mp.clear();
        iota(arr + 1, arr + n + 1, 1);
        dfs(rt, 0, rt);
        priority_queue<pair<vector<int>, int>, vector<pair<vector<int>, int>>, greater<>> q;
        fup(i, 1, n) if(!deg[i]) q.push({{}, i}), id[i] = 1;
        while(q.size()) {
            auto [vec, u] = q.top(); q.pop();
            if(mp.count(vec)) id[u] = mp[vec];
            else id[u] = mp[vec] = ++pid;
            if(!--deg[fa[u]]) {
                int f = fa[u];
                vector<int> vecf;
                for(int v : e[f]) if(v != fa[f]) vecf.emplace_back(id[v]);
                sort(vecf.begin(), vecf.end(), greater<>());
                q.push({ vecf, f });
            }
        }
        sort(arr + 1, arr + n + 1, [rt](int i, int j) {
            return id[i] > id[j];
        });
        int p = 1;
        for(int i = 1, j; i <= n; i = j + 1) {
            j = i;
            while(j < n && id[arr[j+1]] == id[arr[i]]) j++;
            fup(t, i, j) rk[rt][arr[t]] = p;
            p += j - i + 1;
        }
        // fup(i, 1, n) cerr << id[i] << " \n"[i==n];
        // fup(i, 1, n) cerr << arr[i] << " \n"[i==n];
        // fup(i, 1, n) cerr << rk[rt][i] << " \n"[i==n];
    }
    void slv() {
        // build(1);
        fup(i, 1, n) build(i);
        cin >> m;
        for(int i = 1, s, t, ox, oy, r; i <= m; i++) {
            cin >> s >> t >> ox >> oy >> r;
            cout << (rk[s][t] <= r) << "\n";
        }
    }
}
namespace SolR1 {
    void slv() {
        cin >> m;
        for(int i = 1, s, t, ox, oy, r; i <= m; i++) {
            cin >> s >> t >> ox >> oy >> r;
            if(ox + oy == 0) cout << (s == t) << "\n";
            else if(ox + oy == 1) cout << 1 << "\n";
            else cout << dis(s, t) << "\n";
        }
    }
}
namespace SolJH {
    int x = 1;
    int calc(int u, int v, int r) {
        if(u == x) {
            if(v != x) return (r >= 2);
            else return 1;
        } else {
            if(v == x) return (r >= 2);
            else if(u == v) return 1;
            else return (r >= 3);
        }
    }
    void slv() {
        // cerr << "???" << "\n";
        fup(i, 1, n) if(deg[i] > 1) x = i;
        cin >> m;
        // cerr << x << "\n";
        for(int i = 1, s, t, ox, oy, r; i <= m; i++) {
            cin >> s >> t >> ox >> oy >> r;
            vector<int> allx, ally;
            if(!ox || s == t) allx = { s };
            else {
                if(s == x) allx = { s, t };
                else if(t == x) allx = { s, t };
                else allx = { s, x, t };
            }
            if(!oy || s == t) ally = { t };
            else {
                if(s == x) ally = { s, t };
                else if(t == x) ally = { s, t };
                else ally = { s, x, t };
            }
            int ans = 0;
            for(int i : allx) for(int j : ally) ans += calc(i, j, r);
            cout << ans << "\n";
        }
    }
}
namespace SolR2 {
    void slv() {
        cin >> m;
        for(int i = 1, s, t, ox, oy, r; i <= m; i++) {
            cin >> s >> t >> ox >> oy >> r;
        }
    }
}

main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> cid >> n;

    lld _c = 0;
    for(int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        e[u].emplace_back(v);
        e[v].emplace_back(u);
        ++deg[u], ++deg[v];
    }
    fup(i, 1, n) _c += 1ll * deg[i] * deg[i];
    // cerr << _c << "\n";
    dfs(1, 0);
    fup(t, 1, 19) fup(i, 1, n) if(i + (1 << t) - 1 <= n)
        st[i][t] = cmp(st[i][t-1], st[i+(1<<(t-1))][t-1]);
    switch(cid) {
        case 1:
            SolJH::slv();
            break;
        case 2:
            SolR1::slv();
            break;
        case 3:
        case 4:
            SolR2::slv();
            break;
        case 5:
        case 6:
        case 7:
        case 8:
            SolBF::slv();
            break;
        default:
            exit(1);
    }
}