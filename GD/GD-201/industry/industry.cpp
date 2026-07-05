#include <bits/stdc++.h>
#define int long long
#define LL long long
using namespace std;
char gc(){return getchar(); }
LL read(){
    LL x = 0, s = 1;
    scanf("%lld", &x); return x;
    char ch = gc();
    while(ch < '0' || ch > '9')s = ch == '-' ? -1 : s, ch = gc();
    while('0' <= ch && ch <= '9')x = (x << 1ll) + (x << 3ll) + (ch ^ 48), ch = gc();
    return x * s;
}

const int N = 1e5 + 100;

int cid;

int n, m;
vector<int> e[N];

int dep[N], fa[N][22];
void dfs1(int x, int fr){
    fa[x][0] = fr; dep[x] = dep[fr] + 1;
    for(int y : e[x])
        if(y != fr)dfs1(y, x);
}
int LCA(int x, int y){
    if(dep[x] < dep[y])swap(x, y);
    for(int i = 20; i >= 0; i --)
        if(dep[fa[x][i]] >= dep[y])x = fa[x][i];
    if(x == y)return x;
    for(int i = 20; i >= 0; i --)
        if(fa[x][i] != fa[y][i])x = fa[x][i], y = fa[y][i];
    return fa[x][0];
}
void pre(){
    dfs1(1, 0);
    for(int j = 1; j <= 20; j ++)
        for(int i = 1; i <= n; i ++)fa[i][j] = fa[fa[i][j - 1]][j - 1];
}


int ans[N];

vector<int> gl;
void gtl(int x, int y){
    gl.clear();
    int lc = LCA(x, y);
    gl.push_back(lc);
    while(x != lc)gl.push_back(x), x = fa[x][0];
    while(y != lc)gl.push_back(y), y = fa[y][0];
}

namespace C11{
    int ct;
    int check(int x, int y){
        if(x == y)return 1;
        if(x == ct)return 2;
        else{
            if(y == ct)return 2;
            else return 3;
        }
    }
    vector<int> gl;
    void func11(){
        ct = 1;
        for(int i = 1; i <= n; i ++)
            if(e[i].size() > 1)ct = i;
        for(int z = 1; z <= m; z ++){
            int s = read(), t = read(), ox = read(), oy = read(), r = read();
            gtl(s, t);
            for(int x : gl){
                if(x != s && !ox)continue;
                for(int y : gl){
                    if(y != t && !oy)continue;
                    ans[z] += check(x, y) <= r;
                }
            }
        }
    }
}
namespace C22{
    void func22(){
        for(int z = 1; z <= m; z ++){
            int s = read(), t = read(), ox = read(), oy = read(), r = read();
            int d = dep[s] + dep[t] - (dep[LCA(s, t)] << 1) + 1;
            if(ox && oy)ans[z] = d;
            else ans[z] = 1;
        }
    }
}

const int K = 2100;
namespace C56{
    int ord[K][K], idx;

    int mxd[K], tf[K];
    vector<int> gp[K], g[K];
    void dfs2(int x){
        for(int y : e[x])
            if(y != tf[x])tf[y] = x, dfs2(y), mxd[x] = max(mxd[y], mxd[x]);
        mxd[x] ++; gp[mxd[x]].push_back(x);
    }


    int ns;
    bool big(int x, int y){return x > y; }
    bool cmp(int x, int y){
        for(int i = 0; i < min(g[x].size(), g[y].size()); i ++){
            if(ord[ns][g[x][i]] < ord[ns][g[y][i]])return 1;
            if(ord[ns][g[x][i]] > ord[ns][g[y][i]])return 0;
        }
        return g[x].size() < g[y].size();
    }
    void calc(){
        idx = 0;
        for(int i = 1; i <= n; i ++)mxd[i] = tf[i] = 0, gp[i].clear(), g[i].clear();
        dfs2(ns);

        for(int z = 1; z <= n && gp[z].size(); z ++){
            if(z == 1){
                idx = 1;
                for(int x : gp[z])ord[ns][x] = 1;
                continue;
            }
            for(int x : gp[z]){
                for(int y : e[x])
                    if(y != tf[x])g[x].push_back(ord[ns][y]);
                sort(g[x].begin(), g[x].end(), big);
            }
            sort(gp[z].begin(), gp[z].end(), cmp);
            for(int i = 0; i < gp[z].size(); i ++){
                if(i == 0 || cmp(gp[z][i - 1], gp[z][i]))idx ++;
                ord[ns][gp[z][i]] = idx;
            }
        }

        for(int i = 1; i <= n; i ++)ord[ns][i] = idx - ord[ns][i] + 1;
    }

    void func56(){
        for(int i = 1; i <= n; i ++)ns = i, calc();


        for(int z = 1; z <= m; z ++){
            int s = read(), t = read(), ox = read(), oy = read(), r = read();
            ans[z] = ord[s][t] <= r;
//            gtl(s, t);
//            for(int x : gl){
//                if(x != s && !ox)continue;
//                for(int y : gl){
//                    if(y != t && !oy)continue;
//                    ans[z] += ord[x][y] <= r;
//                }
//            }
        }
    }

}


void solve(int tid){
    n = read();
    for(int i = 1; i <= n - 1; i ++){int u = read(), v = read(); e[u].push_back(v); e[v].push_back(u); }//cerr << "UV:" << u << "," << v << "\n"; }
    m = read();

//    cerr << "GNM:" << n << "," << m << "\n";
    pre();

//    C56::func56();

    if(cid == 1)C11::func11();
    else if(cid == 2)C22::func22();
    else C56::func56();


    for(int i = 1; i <= m; i ++)printf("%lld\n", ans[i]);
}

signed main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    cid = read();
    int tii = 1;
    for(int z = 1; z <= tii; z ++)solve(z);
    return 0;
}
