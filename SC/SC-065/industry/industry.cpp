#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
const int N = 1e5 + 10;
int cid;
int n, m;
vector<int> g[N];

namespace Special_A{
    void solve(){
        int rt;
        for(int i = 1; i <= n; i++)
            if(g[i].size() == n - 1) rt = i;
        for(int i = 1; i <= m; i++){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            set<int> x, y; x.insert(s), y.insert(t);
            if(ox == 1 && s != t) x.insert(rt), x.insert(t);
            if(oy == 1 && s != t) y.insert(rt), y.insert(s);
            int res = 0;
            for(int v1 : x)
                for(int v2 : y){
                    if(v1 == v2){res++; continue;}
                    if(v1 == rt){
                        if(r >= 2) res++;
                    }
                    else{
                        if(v2 == rt && r >= 2) res++;
                        if(v2 != rt && r >= 3) res++;
                    }
                }
            cout << res << endl;
        }
    }
}

namespace BF{
    int f[15][15][15]; vector<int> vec[15];
    vector<int> hav;
    void _dfs(int u, int fa, int cur){
        vec[cur].push_back(u);
        for(int v : g[u]) if(v != fa) _dfs(v, u, cur);
    }
    int comp(int x, int y, int rt){
        int sx = vec[x].size(), sy = vec[y].size();
        if(sx == 0 && sy == 0){
            f[rt][x][y] = f[rt][y][x] = 2;
            return 2;
        }
        if(sx == 0 && sy != 0){
            f[rt][x][y] = 0, f[rt][y][x] = 1;
            return 0;
        }
        if(sx != 0 && sy == 0){
            f[rt][x][y] = 1, f[rt][y][x] = 0;
            return 1;
        }
        for(int i = 0; i < min(vec[x].size(), vec[y].size()); i++){
            int flag = comp(vec[x][i], vec[y][i], rt);
            if(flag == 2) continue;
            else if(flag == 1){
                f[rt][y][x] = 0, f[rt][x][y] = 1;
                return 1;
            }
            else{
                f[rt][x][y] = 0, f[rt][y][x] = 1;
                return 0;
            }
        }
        if(vec[x].size() == vec[y].size()){
            f[rt][x][y] = f[rt][y][x] = 2;
            return 2;
        }
        f[rt][x][y] = (vec[x].size() > vec[y].size());
        f[rt][y][x] = f[rt][x][y] ^ 1;
        return f[rt][x][y];
    }
    void dfs(int u, int fa, int rt){
        for(int v : g[u]) if(v != fa) dfs(v, u, rt);
        for(int v : g[u]) if(v != fa) _dfs(v, u, u);
        sort(vec[u].begin(), vec[u].end(), [&](int x, int y){
            return f[rt][x][y] == 1 ? 1 : 0;
        });
        for(int v : hav) comp(u, v, rt);
        hav.push_back(u);
    }
    void solve(){
        memset(f, -1, sizeof(f));
        for(int i = 1; i <= n; i++)
            for(int j = 1; j <= n; j++) f[i][j][j] = 2;
        for(int i = 1; i <= n; i++){
            for(int j = 1; j <= n; j++) vec[j].clear();
            dfs(i, 0, i);
        }
        for(int i = 1; i <= m; i++){
            int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
            int cnt = 1; for(int x = 1; x <= n; x++) if(f[s][x][t] == 1) cnt++;
            cout << (cnt <= r) << endl;
        }
    }
}

signed main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> cid;
    cin >> n;
    for(int i = 1; i < n; i++){
        int u, v; cin >> u >> v;
        g[u].push_back(v), g[v].push_back(u);
    }
    cin >> m;
    if(cid == 1){
        Special_A::solve();
        return 0;
    }
    BF::solve();
    return 0;
}