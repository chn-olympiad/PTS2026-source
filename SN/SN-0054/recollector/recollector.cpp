//SN-0054 jiangzhengyang xianshitieyizhongxue
#include <bits/stdc++.h>
using namespace std;

#define fir first
#define sec second
#define pb push_back
#define bs basic_string
#define sz(v) (LL)(v).size()
#define cir(x) rep(__tmp, 1, x)
#define rd(x) scanf("%lld", &(x))
#define all(v) (v).begin(), (v).end()
#define erg(i, pre, x) for(LL i = (pre)[x];i;i = a[i].next)
#define rep(i, l, r) for(LL i = (l), _tmp = (r);i <= _tmp;i++)
#define per(i, l, r) for(LL i = (l), _tmp = (r);i >= _tmp;i--)
typedef long long LL;
typedef pair<LL, LL> PII;
const LL INF = 0x3f3f3f3f3f3f3f3f, INF_BIT = 0x3f;

const LL N = 21, ST = (1 << 20), MOD = 998244353;

LL id, t;
LL n;
LL u, v;

struct Node{ LL from, to, next; };
Node a[N * 2];
LL ind;
LL pre[N];
void add(LL u, LL v){ ind++; a[ind] = {u, v, pre[u]}; pre[u] = ind; }

LL ksm(LL a, LL b){
    a %= MOD;
    LL ret = 1;
    while(b){
        if(b % 2) ret = ret * a % MOD;
        a = a * a % MOD;
        b /= 2;
    }
    return ret;
}
#define getny(x) ksm(x, MOD - 2)
LL ny[N];
void init(LL n){
    rep(i, 1, n) ny[i] = getny(i);
}

// char tmp[100];
char* tof(LL x, LL lim = 100){
    char* tmp = new char[100];
    x %= MOD;
    rep(i, 0, lim) rep(j, 1, lim) if(i * getny(j) % MOD == x){
        if(j == 1) sprintf(tmp, "%lld", i);
        else sprintf(tmp, "%lld/%lld", i, j);
        return tmp;
    }
    sprintf(tmp, "%lld", x);
    return tmp;
}

LL fath[N];
LL sz[N];
bs<LL> dfn;
void dfs(LL x, LL fa){
    fath[x] = fa;
    sz[x] = 1;
    erg(i, pre, x){
        LL to = a[i].to;
        if(to == fa) continue;
        dfs(to, x);
        sz[x] += sz[to];
    }
    dfn += x;
}
bool vis[ST];
LL down[ST][N];
LL gong[ST];
void init(){
    rep(st, 0, (1 << n) - 1) vis[st] = true;
    rep(st, 0, (1 << n) - 1) rep(p, 1, n){
        LL x = dfn[p - 1];
        LL c = 0, cp = 0;
        erg(i, pre, x){
            LL to = a[i].to;
            if(to == fath[x]) continue;
            if((st >> (to - 1)) & 1) c++, cp = to;
        }
        if(c > 1){
            vis[st] = false;
            break;
        }
        down[st][x] = down[st][cp] + 1;
    }
    rep(st, 0, (1 << n) - 1){
        gong[st] = 0;
        rep(i, 2, n) if(((st >> (i - 1)) & 1) == 0){
            gong[st] += sz[i];
        }
    }
}

LL d[N][ST];

LL ans;

void solve(){
    init(20);
    rd(id), rd(t);
    cir(t){
        rd(n);
        
        if(n > 20){
            cir(n - 1) rd(u), rd(v);
            puts("0");
            continue;
        }
        
        ind = 0;
        rep(i, 1, n) pre[i] = 0;
        
        ans = 0;
        
        cir(n - 1) rd(u), rd(v), add(u, v), add(v, u);
        
        dfn.clear();
        dfs(1, 0);
        init();
        
        rep(i, 0, n) rep(st, 0, (1 << n) - 1) d[i][st] = 0;
        d[0][0] = 1;
        rep(i, 0, n - 1){
            LL x = dfn[i];
            rep(st, 0, (1 << n) - 1) if(vis[st] && d[i][st]){
                // printf("i=%lld st=%lld\n", i, st);
                LL tot = 0;
                erg(i, pre, x){
                    LL to = a[i].to;
                    if(to == fath[x]) continue;
                    tot += down[st][to];
                }
                if(tot == 0){
                    // printf("-> i=%lld st=%lld\n", i + 1, st);
                    d[i + 1][st] = (d[i + 1][st] + d[i][st]) % MOD;
                    continue;
                }
                tot = ny[tot];
                LL ti = i;
                erg(i, pre, x){
                    LL to = a[i].to;
                    if(to == fath[x]) continue;
                    LL tst = (st | (1 << (to - 1)));
                    // printf("-> i=%lld st=%lld\n", ti + 1, tst);
                    d[ti + 1][tst] = (d[ti + 1][tst] + d[ti][st] * down[st][to] % MOD * tot % MOD) % MOD;
                }
            }
        }
        // puts("---");
        
        rep(st, 0, (1 << n) - 1){
            // printf("st=%lld : %s %lld\n", st, tof(d[n][st]), gong[st]);
            ans = (ans + d[n][st] * gong[st] % MOD) % MOD;
        }
        printf("%lld\n", ans);
    }
}

int main(){
    // freopen("D:\\day1\\recollector\\recollector2.in", "r", stdin);  //std=
    // freopen("1.out", "w", stdout);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    
    solve();
    return 0;
}
