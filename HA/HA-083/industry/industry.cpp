#include <bits/stdc++.h>

using namespace std;
const int N = 1e5+5; 
int n, cid, rt, q, ft[N], rk[2005][2005], id[N]; 
vector <int> e[N]; 
string ts[N]; 

vector <int> gets (int x, int y) {
    if (x == y) return {x}; 
    if (x == rt || y == rt) return {x, y}; 
    return {x, y, rt}; 
}
int dis (int x, int y) {
    if (x == y) return 1; 
    if (x == rt || y == rt) return 2;
    return 3; 
}
void dfs (int p, int fa) {
    ft[p] = fa; 
    for (int i : e[p]) {
        if (i == fa) continue; 
        dfs(i, p); 
    }
    sort(e[p].begin(), e[p].end(), [&](int x, int y) { return ts[x] > ts[y]; });
    ts[p] = ")"; 
    for (int i : e[p]) if (i != fa) ts[p] += ts[i]; 
    ts[p] += '(';  
}

int main () {
    freopen("industry.in", "r", stdin); 
    freopen("industry.out", "w", stdout); 
    cin >> cid >> n;
    for (int i = 1;i < n;i++) {
        int x, y; cin >> x >> y; 
        e[x].push_back(y); e[y].push_back(x); 
    } 
    if (n <= 2000) {
        for (int i = 1;i <= n;i++) {
            for (int j = 1;j <= n;j++) ts[j] = ""; 
            dfs(i, 0); 
            for (int j = 1;j <= n;j++) id[j] = j; 
            sort(id+1, id+1+n, [&](int x, int y) { return ts[x] > ts[y]; }); 
            rk[i][id[1]] = 1; int ls = 1; 
            for (int j = 2;j <= n;j++) {
                if (ts[id[j]] != ts[id[j-1]]) ls = j; 
                rk[i][id[j]] = ls; 
            }
        } 
        cin >> q; 
        while (q--) {
            int s, t, ox, oy, r; 
            cin >> s >> t >> ox >> oy >> r; 
            cout << (rk[s][t] <= r) << "\n"; 
        }
        return 0; 
    }
    for (int i = 1;i <= n;i++) if (e[i].size() == n-1) { rt = i; break; }
    cin >> q; 
    while (q--) {
        int s, t, ox, oy, r; 
        cin >> s >> t >> ox >> oy >> r; 
        vector <int> tx, ty; 
        if (ox == 0) {
            tx.push_back(s); 
        }
        else {
            tx = gets(s, t); 
        }
        if (oy == 0) {
            ty.push_back(t); 
        }
        else ty = gets(s, t); 
        int ans = 0; 
        for (int i : tx) for (int j : ty) if (dis(i, j) <= r) ans++; 
        cout << ans << "\n"; 
    }
    return 0; 
}