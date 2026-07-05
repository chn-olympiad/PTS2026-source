#include <bits/stdc++.h>
#define filename "industry"
#define upw(i, a, b) for(int i = (a); i <= (b); ++i)
#define dnw(i, a, b) for(int i = (a); i >= (b); --i)
using namespace std;

#define inf 0x3f3f3f3f
#define Linf 0x3f3f3f3f3f3f3f3fll
#define pii pair<int, int>
#define all(v) v.begin(), v.end()

template<class T> bool vmin(T &a, T b) { return b < a ? (a = b, 1) : 0; }
template<class T> bool vmax(T &a, T b) { return b > a ? (a = b, 1) : 0; }
template<class T> void clear(T &a) { T().swap(a); }

int Type;

const int N = 1e5 + 5;

int n, q;
vector<int> G[N];

namespace sub1 {
    int dep[N], sz[N], son[N], par[N];
    void DFS1(int u, int fa) {
        sz[u] = 1, dep[u] = dep[fa] + 1, par[u] =fa;
        for(auto v : G[u]) if(v != fa) {
            DFS1(v, u);
            sz[u] += sz[v];
            if(sz[v] > sz[son[u]]) son[u] = v;
        }
    }
    int top[N];
    void DFS2(int u, int t) {
        top[u] = t;
        if(son[u]) DFS2(son[u], t);
        for(auto v : G[u]) if(v != son[u] && v != par[u]) DFS2(v, v);
    }
    int LCA(int u, int v) {
        while(top[u] != top[v]) {
            if(dep[top[u]] < dep[top[v]]) swap(u, v);
            u = par[top[u]];
        }
        return dep[u] < dep[v] ? u : v;
    }
    int dis(int u, int v) {
        return dep[u] + dep[v] - 2 * dep[LCA(u, v)];
    }
    void main() {
        DFS1(1, 0);
        DFS2(1, 1);
        cin >> q;
        upw(round, 1, q) {
            int s, t, o1, o2, r;
            scanf("%d%d%d%d%d", &s, &t, &o1, &o2, &r);
            if(o1 == 0 && o2 == 0) {
                cout << (s == t) << '\n';
            }
            else if(o1 == 1 && o2 == 0) {
                cout << 1 << '\n';
            }
            else if(o1 == 0 && o2 == 1) {
                cout << 1 << '\n';
            }
            else {
                cout << (1 + dis(s, t)) << '\n';
            }
        }
    }
}

namespace sub2 {
    int par[N];
    void DFS(int u, int fa) {
        par[u] = fa;
        for(auto v : G[u]) if(v != fa) DFS(v, u);
    }
    map<pii, int> mp;
    bool cmp(int u, int v) {
        //cerr << u << ' ' << v << '\n';
        vector<int> vec1, vec2;
        for(auto x : G[u]) if(x != par[u]) vec1.push_back(x);
        for(auto x : G[v]) if(x != par[v]) vec2.push_back(x);
        if(!vec1.empty()) sort(all(vec1), cmp);
        if(!vec2.empty()) sort(all(vec2), cmp);
        int sz = min(vec1.size(), vec2.size());
        upw(i, 0, sz - 1) {
            if(cmp(vec1[i], vec2[i])) return 1;
            if(cmp(vec2[i], vec1[i])) return 0;
        }
        return vec1.size() > vec2.size();
    }
    void main() {
        cin >> q;
        upw(round, 1, q) {
            cerr << "?\n";
            int s, t, o1, o2, r; cin >> s >> t >> o1 >> o2 >> r;
            DFS(s, 0);
            int rk = 1;
            upw(x, 1, n) rk += cmp(x, t), cerr << '\n';
            cout << (rk <= r) << '\n';
        }
    }
}

void WaterM() {
    cin >> Type;
    cin >> n;
    upw(i, 1, n - 1) {
        int u, v; cin >> u >> v;
        G[u].push_back(v), G[v].push_back(u);
    }
    if(Type == 2) return sub1::main();
    return sub2::main();
}

signed main() {
    freopen(filename".in", "r", stdin), freopen(filename".out", "w", stdout);
    signed _ = 1;
    //scanf("%d", &Type);
    //scanf("%d", &_);
    upw(round, 1, _) {
        WaterM();
    }
    return 0;
}
