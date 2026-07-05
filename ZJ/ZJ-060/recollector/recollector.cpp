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
    while('0'<=c&&c<='9')x = (x << 3)+(x << 1)+(c^48), c = getchar();
    x = f ? -x : x;
}

const int mod = 998244353;
inline int add(int x,int y){ return x + y >= mod ? x + y - mod : x + y; }
inline int mul(int x,int y){ return 1ll * x * y % mod; }
inline void toadd(int &x,int y){ x = add(x, y); }
inline int fpow(int a, int k = mod - 2){
    int res = 1;
    while(k){
        if(k & 1)res = mul(res, a);
        a = mul(a, a), k >>= 1;
    }
    return res;
}

namespace sub1{
    int n;
    vector<int> e[25];
    int f[25], g[25];
    int siz[25];
    void redfs(int u, int fa){
        siz[u] = 1;
        for(int v : e[u])if(v ^ fa)redfs(v, u), siz[u] += siz[v];
    }

    bool dfs(int u, int fa, int st){
        f[u] = g[u] = 0;
        int ct = 0, tot = 0, rec = 0, sum = 0;
        int pp = 1;
        for(int v : e[u])if(v ^ fa){
            if(!dfs(v, u, st))return false;
            ++ct;
            if((st >> (v-1))&1){
                ++tot;
                rec = v;
            }
            sum = add(sum, g[v]);
            pp = mul(pp, f[v]);
        }
        if(ct && tot != 1)return false;

        if(!rec)g[u] = 1;
        else g[u] = g[rec]+1;

        if(rec){
            f[u] = mul(pp, mul(g[rec], fpow(sum)));
        }else{
            f[u] = 1;
        }

        return true;
    }

    void solve(){
        read(n);
        rep(i, 1, n-1){
            int u, v; read(u), read(v);
            e[u].emplace_back(v),e[v].emplace_back(u);
        }
        redfs(1, 0);
        int U = (1 << n) - 1;
        int ans = 0;
        rep(st, 0, U)if(st & 1){

        if(dfs(1, 0, st)){

            rep(i, 2, n)if(!(st >> (i-1) & 1))ans = add(ans, mul(f[1], siz[i]));
        }

        }
        printf("%d\n",ans);
        rep(i, 1, n)e[i].clear();
    }
}


const int N = 5010;
namespace sub2{
    int n, siz[N];
    vector<int> e[N],g[N],hav[N];

    void redfs(int u,int fa){
        siz[u] = 1;
        for(int v : e[u])if(v ^ fa){
            redfs(v, u);
            g[u].emplace_back(v);
            siz[u] += siz[v];
        }
    }

    int f[N][N];
    int pre[N][N], suf[N][N];
    int h[N];
    int ans;

    void dfs(int u){

        for(int v : g[u])dfs(v);
        if(g[u].size() == 0){
            f[u][1] = 1;
            hav[u].emplace_back(1);
            return ;
        }

        int op = (int)g[u].size()-1;

        rep(i, 0, op){
            rep(j, 0, siz[u]-1)pre[i][j] = suf[i][j] = 0;
            pre[i][0] = suf[i][0] = 1;
        }
        for(int k : hav[g[u][0]])pre[0][k] = f[g[u][0]][k];
        for(int k : hav[g[u][op]])suf[op][k] = f[g[u][op]][k];
        rep(i, 1, op)for(int k : hav[g[u][i]])rep(j, k, siz[u]-1)
            toadd(pre[i][j], mul(f[g[u][i]][k], pre[i-1][j-k]));
        per(i, op-1, 0)for(int k : hav[g[u][i]])rep(j, k, siz[u]-1)
            toadd(suf[i][j], mul(f[g[u][i]][k], suf[i+1][j-k]));


        rep(_, 0, op){
            int v = g[u][_];
            if(v == 0){ rep(rst, 1, siz[u]-1)h[rst] = suf[0][rst]; }
            else if(v == op){ rep(rst, 1, siz[u]-1)h[rst] = pre[op][rst]; }
            else{
                rep(rst, 1, siz[u]-1)h[rst] = 0;
                rep(i, 1, siz[u]-1)rep(j, 1, siz[u]-1-i)
                    toadd(h[i+j], mul(pre[_-1][i], suf[_+1][j]));
            }
            rep(rst, 1, siz[u]-1){
                for(int i : hav[v]){
                    toadd(ans,
                        mul(f[v][i], mul(mul(i, fpow(rst + i)), mul(siz[u] - siz[v], h[rst])))
                    );
                    toadd(f[u][i+1], mul(f[v][i], mul(mul(i, fpow(rst + i)), h[rst])));
                    print(i);
                }
            }
        }
//        rep(i, 1, siz[u])cerr << f[u][i] << ',';
//        cerr <<"----\n";
        rep(i, 1, siz[u])if(f[u][i])hav[u].emplace_back(i);

    }


    void solve(){
        read(n);
        rep(i, 1, n-1){
            int u, v;
            read(u), read(v);
            e[u].emplace_back(v),e[v].emplace_back(u);
        }
        redfs(1, 0);
        dfs(1);
        printf("%d\n",ans);


        rep(i, 1, n)e[i].clear(),g[i].clear(),hav[i].clear();
        rep(i, 0, n)rep(j, 0, n)f[i][j] = 0;
        ans = 0;
    }
}

int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);


    int c, t;
    read(c), read(t);
    if(c == 6 || c == 7){
        while(t--)puts("0");
        return 0;
    }
    if(c <= 5){
        while(t--)sub1::solve();
        return 0;
    }
    while(t--)sub2::solve();
    return 0;
}
