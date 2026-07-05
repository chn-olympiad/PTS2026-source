#include<cmath>
#include<cstdio>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<vector>
#define mp make_pair
#define fo(i , x , y) for(int i = x ; i <= y ; i++)
#define go(i , x , y) for(int i = x ; i >= y ; i--)
using namespace std;
const int maxn = 5000;
const int mod = 998244353;
int qpow(int a , int b){
    if(b == 0) return 1;
    int ans = qpow(a , b / 2);
    if(b % 2) return 1ll * ans * ans % mod * a % mod;
    else return 1ll * ans * ans % mod;
}
int fac[maxn + 5] , inv[maxn +5];
void init(){
    fac[0] = 1;
    fo(i , 1 , maxn)
        fac[i] = 1ll * fac[i - 1] * i % mod;
    inv[maxn] = qpow(fac[maxn] , mod - 2);
    go(i , maxn - 1 , 0)
        inv[i] = 1ll * inv[i + 1] * (i + 1) % mod;
}
int calinv(int x){
    return 1ll * inv[x] * fac[x - 1] % mod;
}
int n;
vector<int> e[maxn + 5];
int maxdep[maxn + 5] , siz[maxn + 5] , sonsize[maxn + 5] , son[maxn + 5][maxn + 5];
int dp[maxn + 5][maxn + 5] , f[maxn + 5];
int idx , dfn[maxn + 5] , pi[maxn + 5];
bool cmp(int a , int b){
    return dfn[a] > dfn[b];
}
int p , l[maxn + 5];
void cal(int now , int u){
    /*
    if(u == 1){
        cerr << "now:" << now << "\n";
    }
    */
    if(now > sonsize[u]){
        /*
        if(u == 1){
            fo(i , 1 , sonsize[u]){
                cout << "li:" << l[i] << " ";
            }
            cout << "\n";
        }
        */
        int suml = 0;
        fo(i , 1 , sonsize[u])
            suml += l[i];
        fo(i , 1 , sonsize[u]){
            int v = son[u][i];
            int nowp = 1ll * p * l[i] % mod * calinv(suml) % mod;
            f[v] = (f[v] + nowp) % mod;
            dp[u][l[i] + 1] = (dp[u][l[i] + 1] + nowp) % mod;
        }
        return;
    }
    int v = son[u][now];
    int tmpp = p;
    fo(i , 1 , maxdep[v]){
        l[now] = i;
        p = 1ll * tmpp * dp[v][i] % mod;
        cal(now + 1 , u);
        p = tmpp;
    }
}
void dfs(int u , int fa){
    siz[u] = 1;
    dfn[u] = ++idx;
    maxdep[u] = 1;
    for(int v : e[u]){
        if(v == fa) continue;
        son[u][++sonsize[u]] = v;
        dfs(v , u);
        maxdep[u] = max(maxdep[u] , maxdep[v] + 1);
        siz[u] += siz[v];
    }
}
void solve(){
    cin >> n;
    // cerr << n << ":\n";
    fo(i , 1 , n - 1){
        int u , v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1 , 0);

    fo(i , 1 , n) pi[i] = i;
    sort(pi + 1 , pi + 1 + n , cmp);
    fo(i , 1 , n){
        int u = pi[i];
        // cerr << u << " " << "\n";
        if(sonsize[u] == 0){
            dp[u][1] = 1;
            continue;
        }
        p = 1;
        cal(1 , u);
    }

    int ans = 0;
    fo(u , 2 , n){
        // cerr << u << ": " << f[u] << "\n";
        ans = (ans + 1ll * (1 - f[u] + mod) % mod * siz[u] % mod) % mod;
    }
    cout << ans << "\n";


    idx = 0;
    fo(i , 1 , n) e[i].clear() , f[i] = 0 , siz[i] = 0 , sonsize[i] = 0 , dfn[i] = 0;
    fo(i , 1 , n)
        fo(j , 0 , maxdep[i])
            dp[i][j] = 0;
    fo(i , 1 , n) maxdep[i] = 0;
}
int main(){
    freopen("recollector6.in" , "r" , stdin);
    // freopen("recollector.out" , "w" , stdout);
    ios :: sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    init();
    int c , T = 1;
    cin >> c >> T;
    while(T--){
        solve();
    }
}
/*
0 1
5
1 2
1 3
2 4
2 5
*/
