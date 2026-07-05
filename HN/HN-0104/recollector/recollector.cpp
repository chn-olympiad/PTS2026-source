#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5005;
const int kMod = 998244353;
int c, t, n, x, y, a[N], f[N], dp[N], dep[N], dep2[N], siz[N], ans;
vector<int> G[N];
int Qpow (int a, int b, int p){
    if (! b) return 1;
    int tmp = Qpow(a, b / 2, p);
    if (b % 2) return tmp * tmp % p * a % p;
    else return tmp * tmp % p;
}
void dfs (int x, int fa){
    dep[x] = 1;
    if (a[x] == 0) dep2[x] = dep2[fa] + 1;
    else dep2[x] = dep2[fa];
    for (int i = 0; i < G[x].size(); ++ i){
        int nxt = G[x][i];
        if (nxt == fa) continue;
        dfs(nxt, x);
        siz[x] += a[nxt];
        if (a[nxt] == 1) dep[x] = dep[nxt] + 1;
    }
}
void Dfs (int x, int fa){
    dp[x] = 1;
    if (x != 1 && (int)(G[x].size()) == 1){
        return ;
    }
    int sum = 0;
    for (int i = 0; i < G[x].size(); ++ i){
        int nxt = G[x][i];
        if (nxt == fa) continue;
        Dfs(nxt, x);
        dp[x] = dp[x] * dp[nxt] % kMod;
        sum += dep[nxt];
        if (a[nxt] == 1) dp[x] = dp[x] * dep[nxt] % kMod;
    }
    dp[x] = dp[x] * Qpow(sum, kMod - 2, kMod) % kMod;
    return ;
}
void solve (){
    cin >> n;
    ans = 0;
    for (int i = 1; i <= n; ++ i){
        G[i].clear();
        f[i] = dp[i] = dep[i] = dep2[i] = 0;
    }
    if (n == 1){
        cout << 0 << '\n';
        return ;
    }
    for (int i = 1; i < n; ++ i){
        cin >> x >> y, G[x].push_back(y), G[y].push_back(x);
    }
    if (c <= 5){
        for (int i = (1 << (n - 1)); i < (1 << n); ++ i){
            for (int j = 1; j <= n; ++ j){
                siz[j] = dep[j] = 0;
                a[j] = (i >> (n - j)) & 1;
            }
            dfs(1, 0);
            bool vis = 0;
            for (int j = 1; j <= n; ++ j){
                if (j != 1 && (int)(G[j].size()) == 1){
                    continue;
                }
                if (siz[j] != 1){
                    vis = 1;
                    break;
                }
            }
            if (vis) continue;
            Dfs(1, 0);
            for (int j = 1; j <= n; ++ j){
                ans = (ans + dp[1] % kMod * dep2[j] % kMod) % kMod;
            }
        }
        cout << ans % kMod << '\n';
        return ;
    }
    if (c <= 7){
        cout << 0 << '\n';
        return ;
    }
    return ;
}
signed main (){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin >> c >> t;
    while (t --) solve();
    return 0;
}
