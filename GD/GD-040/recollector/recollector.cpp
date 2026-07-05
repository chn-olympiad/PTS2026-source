#include <bits/stdc++.h>
#define _rep(i, x, y) for(int i = x; i <= y; ++i)
#define _req(i, x, y) for(int i = x; i >= y; --i)
#define fi first
#define se second
#define pb push_back
#define mst(f, i) memset(f, i, sizeof f)
#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
using namespace std;
typedef long long ll;
typedef pair<int, int> PII;
namespace fastio{
    template<typename T> inline void read(T &t){
        T x = 0, f = 1;
        char c = getchar();
        while(!isdigit(c)){
            if(c == '-') f = -f;
            c = getchar();
        }
        while(isdigit(c)) x = x * 10 + c - '0', c = getchar();
        t = x * f;
    }
    template<typename T, typename ... Args> inline void read(T &t, Args &...args){
        read(t), read(args...);
    }
    void write(int x){printf("%d", x);}
    void writes(int x){printf("%d ", x);}
    void writeln(int x){printf("%d\n", x);}
    void write(ll x){printf("%lld", x);}
    void writes(ll x){printf("%lld ", x);}
    void writeln(ll x){printf("%lld\n", x);}
}
using namespace fastio;
#define multitest() int T; read(T); _rep(tCase, 1, T)
const int N = 5005, _ = 5000;
const ll mod = 998244353;
void add(ll &x, ll y){x = (x + y) % mod;}
ll ksm(ll p, ll h){ll base = p, res = 1; while(h){if(h & 1ll) res = res * base % mod; base = base * base % mod, h >>= 1ll;} return res;}
int tid, n, maxd[N], dep[N], siz[N];
vector<int> G[N];
ll f[N][N], g[N], h[N], cur[N], inv[N];
ll ans;
void dfs(int u, int fa){
    add(ans, dep[u]);
    maxd[u] = 1, siz[u] = 1;
    for(auto &v : G[u]) if(v != fa) dep[v] = dep[u] + 1, dfs(v, u), siz[u] += siz[v], maxd[u] = max(maxd[u], maxd[v] + 1);
    g[0] = 1; int tot = 0;
    for(auto &v : G[u]) if(v != fa){
        _rep(i, 0, tot) _rep(j, 1, maxd[v]){
            add(h[i + j], g[i] * f[v][j]);
        }
        tot += maxd[v];
        _rep(i, 0, tot) g[i] = h[i], h[i] = 0;
    }
    int son = 0;
    for(auto &v : G[u]) if(v != fa){
        son++;
        _rep(i, 0, tot) h[i] = g[i];
        int o = 0; _rep(i, 0, maxd[v]) if(f[v][i] > 0){o = i; break;}
        ll now = ksm(f[v][o], mod - 2);
        _rep(i, 0, tot - maxd[v]){
            cur[i] = h[i + o] * now % mod;
            _rep(j, o, maxd[v]) h[i + j] = (h[i + j] - cur[i] * f[v][j] % mod + mod) % mod;
        }
        _rep(i, 0, tot - maxd[v]) _rep(j, 1, maxd[v]){
            ll t = cur[i] * f[v][j] % mod * j % mod * inv[i + j] % mod;
            add(f[u][j + 1], t);
            ans = (ans - t * siz[v] % mod + mod) % mod;
        }
        _rep(i, 0, tot) h[i] = cur[i] = 0;
    }
    if(!son) f[u][1] = 1;
}
void clr(){
    _rep(i, 0, n) _rep(j, 0, maxd[i]) f[i][j] = 0;
    _rep(i, 0, n) G[i].clear(), maxd[i] = dep[i] = siz[i] = 0, g[i] = h[i] = 0;
    ans = 0;
}
int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    inv[0] = inv[1] = 1; _rep(i, 2, _) inv[i] = (mod - mod / i) * inv[mod % i] % mod;
    read(tid);
    multitest(){
        read(n);
        _rep(i, 2, n){
            int u, v; read(u, v);
            G[u].pb(v), G[v].pb(u);
        }
        dfs(1, 0);
        writeln(ans);
        clr();
    }
    return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
665496238
549034400

*/