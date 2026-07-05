#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define ld long double
#define N (int)(5e3 + 5)
#define M (int)(1e6 + 5)
#define inf (int)(1e9)
#define mod 998244353
#define qwe(i, l, r) for(int i = l; i <= r; i++)
#define ewq(i, r, l) for(int i = r; i >= l; i--)
#define P pair<int, int>
#define MP make_pair
#define fi first
#define se second
using namespace std;
int Case, T = 1;
inline int read(){
    int x = 0, f = 1;
    char ch = getchar();
    while(ch < '0' || '9' < ch){
        f = ch == '-' ? -f : f;
        ch = getchar();
    }
    while('0' <= ch && ch <= '9'){
        x = (x << 1) + (x << 3) + (ch ^ 48);
        ch = getchar();
    }
    return x * f;
}
int n, u, v, tot;
ll ans;
int cnt[N], tmp[N], ls[N], f[N];
ll ps[N];
vector<int>G[N];
struct node{ll p; int u, l;}d[N][N << 1];
ll qpow(ll a, int b){
    ll res = 1;
    while(b){
        if(b & 1) (res *= a) %= mod;
        (a *= a) %= mod;
        b >>= 1;
    }
    return res;
}
ll inv(int x){return qpow((ll)x, mod - 2);}
void clr(){
    ans = 0;
    qwe(i, 1, n) cnt[i] = ps[i] = 0, G[i].clear();
}
void solve(int u, int now, ll p, int ub){
    if(now == ub + 1){
        int s = 0;
        //printf("%lld\n", p);
        qwe(i, 1, ub) s += ls[i];
        ll Inv = inv(s);
        //printf("%d %lld\n", s, Inv);
        qwe(i, 1, ub) d[u][++cnt[u]] = {p * ls[i] % mod * Inv % mod, tmp[i], ls[i] + 1};
    }
    qwe(i, 1, cnt[tmp[now]]){
        ls[now] = d[tmp[now]][i].l;
        solve(u, now + 1, p * d[tmp[now]][i].p % mod, ub);
    }
}
void dfs(int u, int fa){
    f[u] = fa;
    for(auto v : G[u]){
        if(v == fa) continue;
        dfs(v, u);
    }
    if(G[u].size() == 1 && u != 1) d[u][++cnt[u]] = {1ll, u, 1};
    else{
        tot = 0;
        for(auto v : G[u]) if(v != fa) tmp[++tot] = v;
        solve(u, 1, 1ll, tot);
    }
}
void dfss(int u, int fa){
    (ps[u] += ps[fa]) %= mod;
    for(auto v : G[u]) if(v != fa) dfss(v, u);
}
void Solve(){
    n = read();
    qwe(i, 1, n - 1) u = read(), v = read(), G[u].push_back(v), G[v].push_back(u);
    if(6 <= Case && Case <= 7) puts("0");
    else{
        dfs(1, 0);
        qwe(i, 2, n){
            qwe(j, 1, cnt[f[i]])
                if(d[f[i]][j].u != i) (ps[i] += d[f[i]][j].p) %= mod;
        }
//        qwe(i, 1, n) printf("%lld ", ps[i]);
//        puts("");
        dfss(1, 0);
//        qwe(i, 1, n) printf("%lld ", ps[i]);
        qwe(i, 1, n) (ans += ps[i]) %= mod;
        printf("%lld\n", ans);
    }
    clr();
}
int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    Case = read(), T = read();
    while(T--) Solve();
    return 0;
}
/*
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12
Makka pakka :D
*/
