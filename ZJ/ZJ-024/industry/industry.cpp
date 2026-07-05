#include<bits/stdc++.h>
using namespace std;
#define int long long
#define P emplace_back
#define rep(i, a, b) for(int i = (a); i <= (b); i++)
#define per(i, a, b) for(int i = (a); i >= (b); i--)
#define pii pair<int, int>
#define fi first
#define se second
#define all(a) a.begin(), a.end()
#define CLEAR(a, v) memset(a, v, sizeof(a))
bool MBE;
namespace SOLVER {
const int N = 1e5 + 5;
int n, m, fa[N], deg[N], id[N * 2], tim; vector<int> g[N], g2[N * 2], g3[N * 2];
struct Node {int u;}; vector<array<int, 3>> Q[N]; int ans[N];
bool operator <(Node x, Node y) {
    int sz = min(g2[x.u].size(), g2[y.u].size());
    rep(i, 0, sz - 1) {
        if(id[g2[x.u][i]] < id[g2[y.u][i]]) return 0;
        if(id[g2[x.u][i]] > id[g2[y.u][i]]) return 1;
    }
    return g2[x.u].size() > g2[y.u].size();
}
priority_queue<Node> pq;
void dfs(int u, int p) {
    fa[u] = p;
    if(u != 1) {
        for(int v : g[p]) if(v != u && v != fa[p]) g2[u + n].P(v);
        if(p != 1) g2[u + n].P(p + n);
    }
    for(int v : g[u]) if(v != p) g2[u].P(v), dfs(v, u);
} 
int cur[N], t[N * 2];
void add(int x, int v) {for(int i = x; i <= n * 2; i += i & -i) t[i] += v;}
int qry(int x, int s = 0) {for(int i = x; i; i -= i & -i) s += t[i]; return s;}
void dfs2(int u, int p) {
    for(auto [y, r, id] : Q[u]) {
        if(u == y) ans[id] = 1;
        else ans[id] = (n - qry(cur[y]) + 1 <= r);
        // if(id == 4) {
        //     cerr << u << ' ' << y << ' ' << r << ' ' << n - qry(cur[y]) + 1 << endl;
        //     int res = 0; rep(i, 1, n) if(i != u) res += (cur[i] <= cur[y]);
        //     cerr << qry(cur[y]) << ' ' << res << endl;
        // }
    }
    for(int v : g[u]) if(v != p) {
        cur[u] = id[v + n], add(id[v], -1), add(id[v + n], 1);
        dfs2(v, u); add(id[v], 1), add(id[v + n], -1);
    }
    cur[u] = id[u];
}
void MAIN(int task) {
    cin >> n; rep(i, 2, n) {int u, v; cin >> u >> v; g[u].P(v), g[v].P(u);}
    cin >> m; 
    rep(i, 1, m) {
        int x, y, o1, o2, r; cin >> x >> y >> o1 >> o2 >> r;
        Q[x].P(array<int, 3>{y, r, i});
    }
    dfs(1, 0); rep(u, 1, n * 2) {deg[u] = g2[u].size(); for(int v : g2[u]) g3[v].P(u);}
    rep(u, 2, n * 2) if(u != n + 1 && !deg[u]) pq.emplace(Node{u});
    while(pq.size()) {
        vector<Node> q; q.P(pq.top()), pq.pop(); tim++;
        while(pq.size() && !(q.back() < pq.top()) && !(pq.top() < q.back())) 
            q.P(pq.top()), pq.pop();
        for(auto x : q) {
            id[x.u] = tim;
            for(int v : g3[x.u]) if(--deg[v] == 0) {
                sort(all(g2[v]), [&](int x, int y){return id[x] > id[y];});
                pq.emplace(Node{v});
            }
        }
    }
    // rep(i, 2, n * 2) if(i != n + 1) rep(j, 2, n * 2) if(j != n + 1) {
    //     if(id[i] > id[j]) assert(Node{i} < Node{j});
    //     if(id[i] == id[j]) assert(!(Node{i} < Node{j}) && !(Node{j} < Node{i}));
    // }
    // rep(i, 2, n * 2) if(i != n + 1) cerr << i << ' ' << id[i] << endl;
    // rep(i, 2, n * 2) if(i != n + 1) assert(id[i] && id[i] <= n * 2);
    rep(i, 2, n) cur[i] = id[i], add(id[i], 1);
    dfs2(1, 0); rep(i, 1, m) cout << ans[i] << '\n';
}
}
bool MED;
signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin.tie(0), cout.tie(0), ios::sync_with_stdio(0);
    int id, T = 1; cin >> id; while(T--) SOLVER::MAIN(id);
    cerr << (&MBE - &MED) / 1024 << " kb, " << clock() * 1000 / CLOCKS_PER_SEC << " ms" << endl;
}