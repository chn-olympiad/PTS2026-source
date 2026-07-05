#include<bits/stdc++.h>
using namespace std ;
#define int long long
const int N = 5000 + 10 , mod = 998244353 ;
int n ; vector<int>g[N] ;
int sz[N] , ans ; 
int dp[N][N] ;
int f[N][N] , f2[N][N] , inv[N] , tmp[N] , ok[N] , id[N] , mxdep[N] ; 
int Pow(int x, int n ) {
    if(n == 0) return 1 ;
    int a = Pow(x , n / 2) ;
    return a * a % mod * (n & 1  ? x : 1) % mod;
}
mt19937 rnd(random_device{}()) ;
void dfs(int u , int fa ) {
    sz[u] = 1 ; mxdep[u] = 1; 
    int sons = 0 ; 
    for(int v : g[u] ) if(v != fa) dfs(v , u) , sons ++ ,mxdep[u] = max(mxdep[u] , mxdep[v] + 1);
    if(!sons) return dp[u][1] = 1 , void() ;
    shuffle(g[u].begin(),g[u].end(),rnd) ;
    for(int i = 1; i <= n ;i ++ ) f[0][i] = 0 ;
    f[0][0] = 1 ; 
    int cnt = 0 , now = 1 ;
    for(int v : g[u] ) if(v != fa) {
        ++ cnt ;id[v] = cnt; 
        for(int i = 0 ; i <= n ; i ++ ) f[cnt][i] = 0 ;
        for(int i = 1 ;i <= mxdep[v] ; i ++ ) 
            if(dp[v][i]) {
                for(int j = 0; j <= now ; j ++ ) (f[cnt][i + j] += f[cnt - 1][j] * dp[v][i] % mod ) %= mod ;
            }
        now += mxdep[v] ;
        sz[u] += sz[v] ;
    }
    sz[u] = 1 ; now = 1 ;
    for(int i = 1; i <= n ;i ++ ) f2[cnt + 1][i] = 0 ;
    f2[cnt + 1][0] = 1 ; 
    for(int i = g[u].size() - 1 ; i >= 0 ; i -- ) if(g[u][i] != fa) {
        int v = g[u][i] ;
        cnt = id[v] ;
        for(int i = 0 ; i <= n ; i ++ ) f2[cnt][i] = 0 ;
        for(int i = 1 ;i <= mxdep[v] ; i ++ ) 
            if(dp[v][i]) {
                for(int j = 0; j <= now ; j ++ ) (f2[cnt][i + j] += f2[cnt + 1][j] * dp[v][i] % mod ) %= mod ;
            }
        now += mxdep[v] ;
        sz[u] += sz[v] ;
    }
    int ss = 1 ;
    for(int v : g[u] ) if(v != fa) {
        ss += mxdep[v] ;
        for(int i = 0 ;i <= now ; ++ i ) {
            tmp[i] = 0 ;
            for(int j = 0 ; j <= min(i , ss) ; j ++ ) {
                tmp[i] += f[id[v] - 1][j] * f2[id[v] + 1][i - j] % mod ;
                if(tmp[i] >= mod ) tmp[i] -= mod;     
            }
        }
        for(int i = 2 ; i <= mxdep[v] + 1; i ++ ) if(dp[v][i - 1]) {
            int res = 0 ;
            for(int j = 0 ; j <= now ;j ++ )if(tmp[j]) {
                res += inv[j + i - 1] * tmp[j] % mod ;
                if(res >= mod ) res -= mod ;
            }
            (dp[u][i] += res * dp[v][i - 1] % mod *(i - 1) %mod ) %= mod ;
            (ok[v] += res * dp[v][i - 1] % mod *(i - 1) %mod ) %= mod;
        }
        (ans += (1 + mod - ok[v]) * sz[v] % mod ) %= mod ;
    }// dk
}
void solve() {
    ans = 0 ; 
    cin >> n ;
    for(int i = 1 ; i <= n ; i ++ ) {
        g[i].clear() , ok[i] = 0 ;
        for(int j = 0 ; j <= n ;j ++ ) dp[i][j] = 0 ;
    }
    for(int i = 1 ;i  < n ; i ++ ) {
        int x, y ;cin >> x>> y ;
        g[x].push_back(y) ; g[y].push_back(x) ;
    }dfs(1 , 0) ; 
    cout << ans << '\n' ;
}
signed main() {
    freopen("recollector.in","r",stdin) ;
    freopen("recollector.out","w",stdout) ;
    ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0) ; 
    // double TT = clock(); 
    for(int i = 1; i < N; i ++ ) inv[i] = Pow(i , mod - 2) ; 
    int c , t ; cin >> c >> t ;while(t -- ) solve() ;
    // cerr << (clock() - TT) * 1.0 / CLOCKS_PER_SEC << '\n' ;
    return 0 ; 
}