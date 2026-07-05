#include<bits/stdc++.h>
using namespace std;

#define rep(i, s, t) for(int i = s, rep##i = t; i <= rep##i; ++i)
#define per(i, t, s) for(int i = t, per##i = s; i >= per##i; --i)
#define gc getchar 
#define pb push_back

int rd() {
    int x = 0, f = 1;
    char ch = gc();
    while(!isdigit(ch)) {if(ch == '-') f = 0; ch = gc();}
    while(isdigit(ch)) {x = (x << 3) + (x << 1) + (48 ^ ch); ch = gc();}
    return f ? x : -x;
}

constexpr int N = 100005;
int n, m, d[N], rt;
vector<int> G[N];

void solve1(int cs) {
    n = rd();
    rep(i, 2, n) {
        int u = rd(), v = rd();
        G[u].pb(v); G[v].pb(u);
        d[u]++, d[v]++;
    }
    rep(i, 1, n) {
        if(d[i] > 1) {
            rt = i;
            break;
        }
    }
    m = rd();
    rep(i, 1, m) {
        int s = rd(), t = rd(), o1 = rd(), o2 = rd(), r = rd();
        vector<int> S1, S2;
        if(o1 == 1) {
            S1.pb(s); 
            if(t ^ s) S1.pb(t); 
            if((s != t) && (rt != s) && (rt != t)) S1.pb(rt);
        } else S1.pb(s);

        if(o2 == 1) {
            S2.pb(t); 
            if(t ^ s) S2.pb(s); 
            if((s != t) && (rt != s) && (rt != t)) S2.pb(rt);
        } else S2.pb(t);

        int ans = 0;
        for(auto x : S1) for(auto y : S2) {
            int rnk;
            if(x == rt) {
                if(y == x) rnk = 1;
                else rnk = 2;
            } else {
                if(y == x) rnk = 1;
                else if(y == rt) rnk = 2;
                else rnk = 3;
            }
            if(rnk <= r) ans++;
        }
        printf("%d\n", ans);
    }
}

int sz[N], son[N], dfn[N], rnk[N], fa[N], dep[N], top[N], dfc;
int sz1[N];

void dfs1(int u, int lst) {
    fa[u] = lst; sz[u] = 1;
    dep[u] = dep[fa[u]] + 1;
    if(G[u].size() == 1 && lst != 0) sz1[u] = 1;
    for(int v : G[u]) if(v ^ lst) {
        dfs1(v, u); 
        sz[u] += sz[v]; sz1[u] += sz1[v];
        if(!son[u] || sz[v] > sz[son[u]]) son[u] = v;
    }
}

void dfs2(int u, int tp) {
    top[u] = tp;
    dfn[u] = ++dfc;
    rnk[dfc] = u;

    if(son[u]) dfs2(son[u], tp);
    for(int v : G[u]) {
        if(v != fa[u] && v != son[u]) dfs2(v, v);
    }
}

int LCA(int u, int v) {
    while(top[u] != top[v]) {
        if(dep[top[u]] > dep[top[v]]) u = fa[top[u]];
        else v = fa[top[v]];
    }
    if(dep[u] < dep[v]) return u;
    else return v;
}

int dis(int u, int v) {
    return dep[u] + dep[v] - dep[LCA(u, v)] * 2 + 1;
}

void solve2(int cs) {
    n = rd();
    rep(i, 2, n) {
        int u = rd(), v = rd();
        G[u].pb(v), G[v].pb(u);
    }

    dfs1(1, 0);
    dfs2(1, 1);

    m = rd();
    rep(i, 1, m) {
        int s = rd(), t = rd(), o1 = rd(), o2 = rd(), r = rd();
        int ans = 0;
        if(o1 == 0 && o2 == 0) {
            if(s == t) ans = 1;
            else ans = 0;
        } else if(o1 == 1 && o2 == 1) {
            ans = dis(s, t);
        } else ans = 1;
        printf("%d\n", ans);
    }
}

void solve3(int cs) {
    n = rd();
    rep(i, 2, n) {
        int u = rd(), v = rd();
        G[u].pb(v), G[v].pb(u);
    }

    dfs1(1, 0);
    dfs2(1, 1);

    m = rd();
    rep(i, 1, m) {
        int s = rd(), t = rd(), o1 = rd(), o2 = rd(), r = rd();
        bool f = 0;
        int mx = 0;
        for(auto i : G[s]) {
            mx = max(mx, sz1[i]);
            if(i == t) f = 1;
        }
        if(!f || mx != sz1[t]) puts("0");
        else puts("1");
        //printf("%d\n", ans);
    }
}

int main() {
    freopen("industry.in", "r",  stdin);
    freopen("industry.out", "w", stdout);
    int cs = rd();
    //solve3(cs);
    if(cs == 1) solve1(cs);
    else if(cs == 2) solve2(cs);
    else if(cs == 3) solve3(cs);
    return 0;
}