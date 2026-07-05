#include<bits/stdc++.h>
#define int long long
#define gc getchar
#define pc putchar
#define y1 zhang_kevin
#define fo(i, l, r) for(int i = (l); i <= (r); i++)
#define fd(i, l, r) for(int i = (l); i >= (r); i--)
#define fu(i, l, r) for(int i = (l); i <  (r); i++)
#define vec vector
#define pb push_back
#define eb emplace_back
#define pii pair<int, int>
#define fi first
#define se second
using namespace std;
typedef long long ll;
bool ST;
inline int rd(){
    int x = 0; bool f = false;
    char ch = gc();
    while(!isdigit(ch)) f |= ch == '-', ch = gc();
    while(isdigit(ch)) x = (x << 1) + (x << 3) + (ch ^ 48), ch = gc();
    return f ? -x : x;
}
inline void wr(int x){
    if(x < 0) pc('-'), x = -x;
    if(x > 9) wr(x / 10);
    pc(x % 10 + '0');
    return;
}
namespace Solution{
    const int N = 5005, H = 5005, Mod = 998244353;
    inline int fp(int a, int b){
        int res = 1;
        while(b){
            if(b & 1) res = (ll)res * a % Mod;
            a = (ll)a * a % Mod;
            b >>= 1;
        }
        return res;
    }
    inline int inv(int x){return fp(x, Mod - 2);}
    int n, dep[N], len[N], dis[N], ans = 0;
    vec<pii> e[N];
    struct Edge{
        int u, fa;
        bool heavy;
    }edge[N]; int tot = 0;
    inline bool isleaf(int u){
        if(u == 1) return n == 1;
        return e[u].size() == 1;
    }
    inline void dfs1(int u, int fa){
        dep[u] = dep[fa] + 1;
        for(auto v : e[u]) if(v.fi != fa) dfs1(v.fi, u);
        return;
    }
    int box[N];
    inline bool check(){
        fo(i, 1, n) box[i] = 0;
        fu(i, 1, n) box[edge[i].fa] += edge[i].heavy;
        fo(i, 1, n) if(!isleaf(i)) if(box[i] != 1) return false;
        return true;
    }
    inline void getlen(int u, int fa){
        len[u] = 1;
        for(auto v : e[u]){
            if(v.fi == fa) continue;
            getlen(v.fi, u);
            if(edge[v.se].heavy) len[u] = len[v.fi] + 1;
        }
        return;
    }
    inline void getdis(int u, int fa, int w){
        dis[u] = dis[fa] + w;
        for(auto v : e[u]){
            if(v.fi == fa) continue;
            getdis(v.fi, u, !edge[v.se].heavy);
        }
        return;
    }
    inline int getp(int u, int fa){
        if(isleaf(u)) return 1;
        int mul = 1, suml = 0, heavyl = 0;
        for(auto v : e[u]){
            if(v.fi == fa) continue;
            mul = mul * getp(v.fi, u) % Mod;
            suml += len[v.fi];
            if(edge[v.se].heavy) heavyl = len[v.fi];
        }
        int up = (ll)heavyl * inv(suml) % Mod;
        return (ll)mul * up % Mod;
    }
    inline void choose(int x){
        if(x == n){
            if(check()){
                getlen(1, 0), getdis(1, 0, 0);
                int sum = 0;
                fo(i, 1, n) sum = (sum + dis[i]) % Mod;
                ans = (ans + (ll)sum * getp(1, 0) % Mod) % Mod;
            }
            return;
        }
        edge[x].heavy = true, choose(x + 1), edge[x].heavy = false, choose(x + 1);
        return;
    }
    inline void solve(){
        n = rd();
        fu(i, 1, n){
            int u = rd(), v = rd();
            edge[++tot] = {u, v, false};
            e[u].pb({v, tot}), e[v].pb({u, tot});
        }
        if(n <= 20){
            dfs1(1, 0);
            fu(i, 1, n) if(dep[edge[i].u] < dep[edge[i].fa]) swap(edge[i].u, edge[i].fa);
            ans = 0, choose(1), wr(ans), pc('\n');
        }else wr(0), pc('\n');
        fo(i, 1, n) e[i].clear();
        tot = 0;
        return;
    }
    inline void Solve(){
        int c = rd(), T = rd();
        while(T--) solve();
        return;
    }
}
bool ED;
signed main(){
    // clock_t START = clock();
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    Solution::Solve();
    // cerr << (double)(clock() - START) / CLOCKS_PER_SEC << " s" << '\n';
    // cerr << 1.0 * abs(&ED - &ST) / 1024 / 1024 << " MB" << '\n';
    return 0;
}//g++ recollector.cpp -o recollector -O2 -std=gnu++14 -static -Wall -Wextra