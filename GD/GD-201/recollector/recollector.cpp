#include <bits/stdc++.h>
#define int long long
#define LL long long
using namespace std;
char gc(){return getchar(); }
LL read(){
    LL x = 0, s = 1;
//    scanf("%lld", &x); return x;
    char ch = gc();
    while(ch < '0' || ch > '9')s = ch == '-' ? -1 : s, ch = gc();
    while('0' <= ch && ch <= '9')x = (x << 1ll) + (x << 3ll) + (ch ^ 48), ch = gc();
    return x * s;
}

const int mod = 998244353;
const int N = 5100;


int iv[N];
int qpw(int d, int u){
    int res = 1;
    while(u){
        if(u & 1)res = 1ll * res * d % mod;
        d = 1ll * d * d % mod; u >>= 1;
    }
    return res;
}

int n;
vector<int> g[N], e[N];

int tsz[N], mxd[N];
void dfsp(int x, int fr){
    tsz[x] = 1;
    for(int y : g[x]){
        if(y == fr)continue;
        dfsp(y, x); tsz[x] += tsz[y]; mxd[x] = max(mxd[y], mxd[x]); e[x].push_back(y);
    }
    mxd[x] ++;
}

int siz[N];
int f[N][N], ans;

int ps[N], ss[N];
int pf[N][N], sf[N][N];
int h[N];
void clr(int le){
    for(int i = 0; i <= le + 3; i ++){
        ps[i] = ss[i] = 0;
        for(int j = 0; j <= N - 5; j ++)pf[i][j] = sf[i][j] = 0;
    }
}
void dfs(int x){

    for(int y : e[x])dfs(y);


    clr(e[x].size());

    pf[0][0] = 1;
    for(int i = 1; i <= e[x].size(); i ++){
        int y = e[x][i - 1];
        for(int j = 0; j <= mxd[y]; j ++)
            for(int k = 0; k <= ps[i - 1]; k ++)
                pf[i][j + k] = (pf[i][j + k] + (1ll * f[y][j] * pf[i - 1][k] % mod)) % mod;
        ps[i] = ps[i - 1] + mxd[y];
    }

    sf[e[x].size() + 1][0] = 1;
    for(int i = e[x].size(); i >= 1; i --){
        int y = e[x][i - 1];
        for(int j = 0; j <= mxd[y]; j ++)
            for(int k = 0; k <= ss[i + 1]; k ++)
                sf[i][j + k] = (sf[i][j + k] + (1ll * f[y][j] * sf[i + 1][k] % mod)) % mod;
        ss[i] = ss[i + 1] + mxd[y];
    }

    for(int i = 1; i <= e[x].size(); i ++){
        int y = e[x][i - 1];
        for(int j = 0; j <= N - 5; j ++)h[j] = 0;
        for(int j = 0; j <= ps[i - 1]; j ++)
            for(int k = 0; k <= ss[i + 1]; k ++)
                h[j + k] = (h[j + k] + (1ll * pf[i - 1][j] * sf[i + 1][k] % mod)) % mod;
        for(int j = 0; j <= mxd[y]; j ++){
            for(int k = 0; k <= ps[i - 1] + ss[i + 1]; k ++){
                int tmp = 1ll * j * iv[j + k] % mod * h[k] % mod * f[y][j] % mod;
                f[x][j + 1] = (f[x][j + 1] + tmp) % mod;
                ans = (ans + (1ll * (tsz[x] - 1 - tsz[y]) * tmp % mod)) % mod;
            }
        }
    }

    if(!e[x].size())f[x][1] = 1;
    siz[x] ++;
}

void init(){
    for(int i = 1; i <= N - 5; i ++){
        e[i].clear(); g[i].clear(); siz[i] = tsz[i] = mxd[i] = 0;
        for(int j = 0; j <= N - 5; j ++)f[i][j] = 0;
    }
    ans = 0;
}


void solve(int tid){
    init();

    n = read();
    for(int i = 1; i <= n - 1; i ++){int u = read(), v = read(); g[u].push_back(v); g[v].push_back(u); }

    dfsp(1, 0);
    dfs(1);

//    cerr << ans << "\n";

    printf("%lld\n", ans);
}

signed main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    for(int i = 1; i <= N - 5; i ++)iv[i] = qpw(i, mod - 2);

    read(); int tii = read();
    for(int z = 1; z <= tii; z ++)solve(z);
    return 0;
}
