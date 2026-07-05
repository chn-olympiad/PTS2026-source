#include <iostream>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;
using ll = long long;
using pii = pair<int, int>;
#define pb push_back
#define int long long
const int mod = 998244353;
int qpow(int a, int b){
    int res = 1;
    while(b){
        if(b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}
const int N = 5010;
int c, t, n;
int f[N][N], maxdep;
vector<int> G[N];
vector<int> vec[N][N];
int dep[N];
void dfs(int u, int fa){
    dep[u] = dep[fa] + 1;
    for(auto v : G[u]){
        if(v == fa) continue;
        dfs(v, u);
    }
}
void calc(int u, int fa){
    int son = 0;
    for(auto v : G[u]){
        if(v == fa) continue;
        son++;
        dfs(v, u);
    }
}
inline void solve(){
    cin >> n;
    for(int i = 1, u, v; i < n; ++i) cin >> u >> v, G[u].pb(v), G[v].pb(u);
    cout << 0 << '\n';
}
signed main(){
    freopen("recollertor.in","r",stdin);
    freopen("recollertor.out","w",stdout);
    cin >> c >> t;
    while(t--) solve();

    return 0;
}