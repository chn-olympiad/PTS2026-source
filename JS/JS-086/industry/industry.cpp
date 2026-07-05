#include<bits/stdc++.h>
using namespace std;
using uLL = unsigned long long;
using LL = long long;
const int N = 100005;
int c, n, rt;
vector<int>e[N];

int f(int x,int y){
    if(x == rt){
        return 1 + (y != rt);
    }
    else{
        if(y == x) return 1;
        if(y == rt) return 2;
        else return 3;
    }
}

int dep[N], dpmx[N];

uLL shift(uLL x){
    x ^= x >> 13;
    x ^= x << 20;
    x ^= x >> 5;
    x ^= x << 34;
    x ^= x >> 17;
    x ^= x << 55;
    return x;
}
pair<int,uLL> val[N];

void dfs(int u,int fa){
    val[u] = {0, 1};
    dep[u] = dpmx[u] = dep[fa] + 1;
    for(auto v : e[u]){
        if(v == fa) continue;
        dfs(v, u);
        dpmx[u] = max(dpmx[u], dpmx[v]);
        val[u].second ^= shift(val[v].second);
    }
}

bool cmp(int x,int y){
    if(val[x].second == val[y].second) return 0;
    int len1 = e[x].size();
    int len2 = e[y].size();
    for(int j = 0; j < len1 && j < len2; j++){
        if(val[e[x][j]].first < val[e[y][j]].first){
            return 1;
        }
        else if(val[e[x][j]].first > val[e[y][j]].first){
            return 0;
        }
    }
    return (len1 < len2);
}
int F[N][20];
void dfs1(int u,int fa){
    F[u][0] = fa;
    dep[u] = dep[fa] + 1;
    for(int i = 1; i < 20; i++){
        F[u][i] = F[F[u][i - 1]][i - 1];
    }
    for(auto v : e[u]){
        if(v == fa) continue;
        dfs1(v, u);
    }
}
int LCA(int x,int y){
    if(dep[x] < dep[y]) swap(x, y);
    for(int i = 0, p = dep[x] - dep[y]; p; i++, p >>= 1){
        if(p & 1) x = F[x][i];
    }
    if(x == y) return x;
    for(int i = 19; i >= 0; i--){
        if(F[x][i] != F[y][i]){
            x = F[x][i];
            y = F[y][i];
        }
    }
    return F[x][0];
}
int dist(int x,int y){
    return dep[x] + dep[y] - 2 * dep[LCA(x, y)] + 1;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c >> n;
    for(int i = 1; i < n; i++){
        int u, v; cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    if(c == 1){

        for(int i = 1; i <= n; i++){
            if((int)e[i].size() == n - 1){
                rt = i; break;
            }
        }
        int m;
        cin >> m;
        for(int i = 1; i <= m; i++){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            vector<int> S, T;
            if(ox == 0) S = {s};
            else{
                if(s == rt || t == rt){
                    if(s == rt && t == rt) S = {s};
                    else S = {s, t};
                }
                else S = {s, rt, t};
            }
            if(oy == 0) T = {t};
            else{
                if(s == rt || t == rt){
                    if(s == rt && t == rt) T = {t};
                    else T = {s, t};
                }
                else T = {s, rt, t};
            }
            int ans = 0;
            for(auto x : S){
                for(auto y : T){
                    ans += (f(x, y) <= r);
                }
            }
            cout << ans << '\n';
        }
        exit(0);
    }
    if(c == 2){
        dfs1(1, 0);

        int m;
        cin >> m;
        for(int i = 1; i <= m; i++){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if(ox == 1 && oy == 1){
                cout << dist(s, t);
            }
            else if(ox == 0 && oy == 0){
                if(s == t) cout << 1;
                else cout << 0;
            }
            else cout << 1;
            cout << '\n';
        }
        exit(0);
    }
    if(5 <= c && c <= 8){
        int m;
        cin >> m;
        while(m--){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            dfs(s, 0);
            int rk = 0;
            vector<vector<int> >p(n + 1);
            for(int i = 1; i <= n; i++){
                p[dpmx[i]].push_back(i);
            }
            for(int i = n; i >= 2; i--){
                int cnt = p[i].size();
                for(auto j : p[i]){
                    sort(e[j].begin(), e[j].end(), [&](int x,int y){
                        return val[x].first < val[y].first;
                    });
                }
                sort(p[i].begin(), p[i].end(), cmp);

                for(int j = 0; j < cnt; j++){
                    ++rk;
                    if(j && val[p[i][j]].second == val[p[i][j-1]].second) --rk; 
                    val[p[i][j]].first = rk;
                }
            }
            val[s].first = ++rk;
            if(val[t].first <= r) cout << 1 << '\n';
            else cout << 0 << '\n';
        }
        exit(0);
    }

    return 0;
}