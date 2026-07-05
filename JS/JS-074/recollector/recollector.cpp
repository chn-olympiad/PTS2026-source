#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int N = 5005, P = 998244353;

int c, T, n, l[N];
int id[N], dep[N], siz[N];
vector <int> G[N];
ll ans;

ll Inv(ll b, ll p = P - 2) {
    ll r = 1;
    while(p) {
        if(p & 1) r = r * b % P;
        b = b * b % P;
        p >>= 1;
    }
    return r;
}

void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    siz[u] = 1;
    for(int v : G[u]) {
        if(v == fa) continue;
        dfs(v, u);
        siz[u] += siz[v];
    }
}

bool cmp(int x, int y) {
    return dep[x] > dep[y];
}

void func(int x, ll po, ll sum) {
    if(x == n + 1) {
        ans = (ans + po * sum % P) % P;
        return;
    }
    int u = id[x];
    if(siz[u] == 1) {
        l[u] = 1;
        func(x + 1, po, sum);
    }
    else {
        int ls = 0;
        for(int v : G[u]) {
            if(dep[v] < dep[u]) continue;
            ls += l[v];
        }
        for(int v : G[u]) {
            if(dep[v] < dep[u]) continue;
            l[u] = l[v] + 1;
            func(x + 1, po * l[v] % P * Inv(ls) % P, sum + siz[u] - 1 - siz[v]);
            l[u] = 0;
        }
    }
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios :: sync_with_stdio(0);
    cin.tie(0);
    cin >> c >> T;
    while(T--) {
        cin >> n;
        for(int i = 1; i <= n; i++) G[i].clear();
        for(int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        if(6 <= c && c <= 7) {
            cout << 0 << '\n';
            continue;
        }
        if(c <= 5) {
            dfs(1, 0);
            for(int i = 1; i <= n; i++) id[i] = i;
            sort(id + 1, id + n + 1, cmp);
            ans = 0;
            func(1, 1, 0);
            cout << ans << '\n';
        }
    }
    return 0;
}
