#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
int c, n, m, s[N], dep[N], top[N], last[N];
struct sb { int to, next; } a[N];
void add(int u, int v) {
    a[++c] = {v, last[u]};
    last[u] = c;
}
unordered_map<int, unordered_map<int, int> > f;
void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    s[u] = 1;
    for(int i = last[u]; i; i = a[i].next) {
        int v = a[i].to;
        if(v == fa) continue;
        dfs(v, u);
        s[u] += s[v];
        for(auto it : f[v]) top[u] = max(top[u], it.first + 1), f[u][it.first + 1] += it.second;
    }
    if(s[u] == 1) f[u][0]++;
}
bool check(int x, int pos) {
    if(top[pos] < top[x]) return true;
    else if(top[x] < top[pos]) return false;
    for(int i = top[pos]; i >= 0; i--) {
        if(f[pos][i] < f[pos][x]) return true;
        if(f[pos][i] > f[pos][x]) return false;
    }
    return false;
}
signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> n >> n;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    cin >> m;
    while(m--) {
        f.clear();
        for(int i = 1; i <= n; i++) top[i] = 0;
        int s, t, opt1, opt2, pos;
        cin >> s >> t >> opt1 >> opt2 >> pos;
        dfs(s, 0);
        int cnt = 1;
        for(int i = 1; i <= n; i++) {
            if(i == t) continue;
            if(check(i, t)) cnt++;
        }
        cout << (cnt <= pos) << '\n';
    }
    return 0;
}