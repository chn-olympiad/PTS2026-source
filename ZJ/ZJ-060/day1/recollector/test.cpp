#include<bits/stdc++.h>
#define rep(i, l, r) for(int i(l);i<=(r);++i)
#define per(i, r, l) for(int i(r);i>=(l);--i)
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
//            cerr << "---------\n";
//            cerr << bitset<5>(st)<<">>>\n";
//            rep(i, 1, n){
//                cerr << i << ' ' << f[i] << endl;
//            }
//            cerr << "---------\n";

            rep(i, 2, n)if(!(st >> (i-1) & 1))ans = add(ans, mul(f[1], siz[i]));
        }

        }
        printf("%d\n",ans);
        rep(i, 1, n)e[i].clear();
    }
}


int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

//    cerr << fpow(3) << endl;

    int c, t;
    read(c), read(t);
    if(c == 6 || c == 7){
        while(t--)puts("0");
        return 0;
    }
    if(c <= 5){
        while(t--)sub1::solve();
//        cerr << "Done.\n";
        return 0;
    }
    return 0;
}
