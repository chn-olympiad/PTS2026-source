#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 1e5 + 10;
vector<int> g[N];
ll c, n, m, x, d[N],  vis[N], w[N];
void dfs(int k, int now, int dis){
    if(k == now) dis = 0;
    for(int y : g[k]){
        if(vis[y]) continue;
        vis[y] = 1;
        if(dis == -1) dfs(y, now, -1);
        else{
            w[now] += pow(10, dis);
            dfs(y, now, dis + 1);
        }
    }
}
int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin >> c >> n;
    for(int i = 1; i < n; i++){
        int u, v;
        cin >> u >> v;
        d[u]++; d[v]++;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    cin >> m;
    while(m--){
        int s, t, ox, oy, r, k, o;
        cin >> s >> t >> ox >> oy >> r;
        memset(w, 0, sizeof(w));
        for(int i = 1; i <= n; i++) {
            memset(vis, 0, sizeof(vis));
            vis[s] = 1;
            dfs(s, i, -1);
        }
        for(int i = 1; i <= n; i++)
            if(w[i] > w[t]) r--;
        if(r > 0) cout << 1 << endl;
        else cout << 0 << endl;
    }
}
