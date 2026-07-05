#include<bits/stdc++.h>
#define rep(i, l, r) for(int i(l);i<=(r);++i)
#define per(i, r, l) for(int i(r);i>=(l);--i)
#define print(a) cerr<<#a<<"="<<(a)<<endl
using namespace std;

template <typename T>
inline void read(T &x){
    x = 0;
    static char c;
    static bool f;
    c = getchar(), f = 0;
    while(c<'0'||c>'9'){ if(c == '-')f = 1; c = getchar(); }
    while('0'<=c&&c<='9')x = (x << 3) + (x << 1) + (c ^ 48), c = getchar();
    x = f ? -x : x;
}
template <typename T, typename ...Types>
inline void read(T &x, Types &...y){ read(x), read(y...); }

const int N = 1e5 + 10;
const int M = 2010;
int id;
int n, m;
vector<int> e[N];
namespace sub1{
    int d[N],rt;
    void solve(){
        read(n);
        rep(i, 1, n-1){
            int u, v; read(u), read(v);
            ++d[u], ++d[v];
        }
        rep(i, 1, n)if(d[i] == n-1)rt = i;
        read(m);
        int s, t, ox, oy, r;
        while(m--){
            read(s, t, ox, oy, r);
            vector<int> X, Y;
            if(ox){
                if(s != rt && t != rt)X.emplace_back(s),X.emplace_back(t),X.emplace_back(rt);
                else if(s != t)X.emplace_back(s), X.emplace_back(t);
                else X.emplace_back(s);
            }else X.emplace_back(s);
            if(oy){
                if(s != rt && t != rt)Y.emplace_back(s),Y.emplace_back(t),Y.emplace_back(rt);
                else if(s != t)Y.emplace_back(s), Y.emplace_back(t);
                else Y.emplace_back(s);
            }else Y.emplace_back(t);

            int res = 0;
            for(int x : X)for(int y : Y){
                int rk = 0;
                if(x == rt){
                    rk = (y == rt ? 1 : 2);
                }else{
                    if(y == x)rk = 1;
                    else if(y == rt)rk = 2;
                    else rk = 3;
                }
                res += (rk <= r);
            }
            printf("%d\n",res);
        }
    }
}
namespace sub2{
    int st[N][18];
    int dep[N];
    void dfs(int u,int fa){
        dep[u] = dep[fa] + 1;
        st[u][0] = fa;
        rep(i, 1, 17)st[u][i] = st[st[u][i-1]][i-1];
        for(int v : e[u])if(v ^ fa)dfs(v, u);
    }
    inline int LCA(int x,int y){
        if(dep[y] < dep[x])swap(x, y);
        int t = dep[y] - dep[x];
        per(i, 17, 0)if(t >> i & 1)y = st[y][i];
        if(x == y)return x;
        per(i, 17, 0)if(st[x][i] ^ st[y][i])
            x = st[x][i], y = st[y][i];
        return st[x][0];
    }
//    inline int cmp(int x,int y){ return dep[x] > dep[y] ? x : y; }
    inline int dist(int x,int y){ return dep[x] + dep[y] - (dep[LCA(x, y)]<<1) + 1; }
//    inline int jiao(int x, int y, int a, int b){ return dist(cmp(LCA(x, a), LCA(x, b)), cmp(LCA(y, a), LCA(y, b))); }
    void solve(){
        dfs(1, 0);
        int s, t, ox, oy, r;
        while(m--){
            read(s, t, ox, oy, r);
            int res = 0;
            if(ox == 1 && oy == 1)res = dist(s, t);
            else if(ox == 0 && oy == 0)res = (s == t);
            else res = 1;
            printf("%d\n",res);
        }
    }
}
namespace sub3{
    vector<int> g[N];

    int rec[2010][2010];
    unordered_map<int,bool> vis[2010];
    inline int cmp(int x,int y){//check x < y
        if(vis[x][y])return rec[x][y];
        vis[x][y] = 1;
        int mn = min(g[x].size(), g[y].size());
        rep(i, 0, mn-1){
            int t = cmp(g[x][i], g[y][i]);
            if(t != -1)return rec[x][y] = t;
        }
        if(g[x].size() == g[y].size())return rec[x][y] = -1;
        return rec[x][y] = (g[x].size() < g[y].size() ? 1 : 0);
    }
    inline bool cp(int x,int y){
        return cmp(x, y) != 0;
    }


    void redfs(int u,int fa,int gg){
        if(gg ^ u)g[gg].emplace_back(u);
        for(int v : e[u])if(v ^ fa)redfs(v, u, gg);
    }
    void dfs(int u,int fa){
        redfs(u, fa, u);
        for(int v : e[u])if(v ^ fa)dfs(v, u);
        sort(g[u].begin(),g[u].end(),cp);
    }

    int t[N],rk[2010][2010];

    void solve(){
        rep(rt, 1, n){
            rep(i, 1, n)vis[i].clear(),g[i].clear();
            dfs(rt, 0);
            rk[rt][rt] = 1;
            rk[rt][g[rt][0]] = 2;
            rep(i, 1, n-2){
                if(cmp(g[rt][i], g[rt][i-1]) == -1)rk[rt][g[rt][i]] = rk[rt][g[rt][i-1]];
                else rk[rt][g[rt][i]] = rk[rt][g[rt][i-1]]+1;
            }
        }
        int s, t, ox, oy, r;
        while(m--){
            read(s, t, ox, oy, r);
            print(rk[s][t]);
            printf("%d\n",rk[s][t] <= r ? 1 : 0);
        }
    }
}

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    read(id);
    if(id == 1)return sub1::solve(),0;

    read(n);
    rep(i, 1, n-1){
        int u, v; read(u, v);
        e[u].emplace_back(v);
        e[v].emplace_back(u);
    }
    read(m);

    if(id == 2)
        return sub2::solve(),0;
//    if(5 <= id && id <= 8)
    return sub3::solve(),0;
    return 0;
}
