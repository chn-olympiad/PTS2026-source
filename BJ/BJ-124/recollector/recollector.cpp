#include <iostream>
#include <vector>
#include <cstring>
using namespace std;
typedef long long ll;
const ll N = 5e3 + 5 , mod = 998244353;
int n , up[N] , sz[N] , dfn[N] , cnt;
ll inv[N << 1] , fac[N << 1] , ans;
ll f[N][N] , g[N] , tmp1[N] , tmp2[N] , tmp3[N];
vector <int> e[N] , h[N];
ll qpow(ll x , ll y){
    ll ret = 1;
    while (y){
        if (y & 1) ret = ret * x % mod;
        x = x * x % mod;
        y >>= 1;
    }
    return ret;
}
void dfs(int x , int fa){
    up[x] = fa , sz[x] = 1 , dfn[x] = ++cnt;
    for (int y : h[x]){
        if (y != fa){
            dfs(y , x);
            sz[x] += sz[y];
        }
    }
}
void solve(int x){
    if (e[x].empty()){
        f[x][1] = 1;
        g[x] = 1;
        return;
    }
    for (int y : e[x]) solve(y);
    g[x] = g[e[x][0]];
    for (int i = 1;i <= g[x];i++) f[x][i] = f[e[x][0]][i];
    if (e[x].size() == 1){
        ++g[x];
        for (int i = g[x];i >= 2;i--) f[x][i] = f[x][i - 1];
        f[x][1] = 0;
        // cout << "F(" << x << ") = ";
        // for (int i = 1;i <= g[x];i++) cout << f[x][i] << ' ';
        // cout << '\n';
        return;
    }
    for (int i = 1;i < e[x].size();i++){
        cnt = 0;
        int y = e[x][i];
        for (int j = 1;j <= g[x];j++){
            for (int k = 1;k <= g[y];k++){
                tmp1[j + k] += f[x][j] * f[y][k] % mod;
            }
        }
        g[x] += g[y];
        for (int j = 1;j <= g[x];j++){
            f[x][j] = tmp1[j] % mod;
            tmp1[j] = 0;
        }
    }
    // cout << "F(" << x << ") = ";
    // for (int i = 1;i <= g[x];i++) cout << f[x][i] << ' ';
    // cout << '\n';
    ll sum , num;
    for (int i = 0;i < e[x].size();i++){
        int y = e[x][i];
        for (int j = 1;j <= g[x];j++) tmp2[j] = f[x][j];
        for (int j = g[x] - g[y];j >= 1;j--){
            tmp1[j] = tmp2[j + g[y]] * qpow(f[y][g[y]] , mod - 2) % mod;
            for (int k = 1;k <= g[y];k++) tmp2[j + k] = (tmp2[j + k] - f[y][k] * tmp1[j] % mod + mod) % mod;
        }
        // cout << "G(" << y << ") = ";
        // for (int i = 1;i <= g[x] - g[y];i++) cout << tmp1[i] << ' ';
        // cout << '\n';
        sum = 0;
        for (int j = 1;j <= g[y];j++){
            for (int k = 1;k <= g[x] - g[y];k++){
                num = f[y][j] * tmp1[k] % mod * inv[j + k] % mod * fac[j + k - 1] % mod;
                sum += num * k % mod;
                tmp3[j + 1] = (tmp3[j + 1] + num * j) % mod;
            }
        }
        ans += sum * sz[y] % mod;
        for (int i = 1;i <= g[x] - g[y];i++) tmp1[i] = 0;
    }
    g[x] = 0;
    for (int i = 0;i < e[x].size();i++) g[x] = max(g[x] , g[e[x][i]] + 1);
    for (int i = 1;i <= g[x];i++){
        f[x][i] = tmp3[i];
        tmp3[i] = 0;
    }
    // cout << "F(" << x << ")\n";
    // for (int i = 1;i <= g[x];i++) cout << f[x][i] << ' ';
    // cout << '\n';
}
int main(){
    freopen("recollector.in" , "r" , stdin);
    freopen("recollector.out" , "w" , stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int case_id , cases;
    cin >> case_id >> cases;
    while (cases--){
        cin >> n;
        fac[0] = 1;
        for (int i = 1;i <= 2 * n;i++) fac[i] = fac[i - 1] * i % mod;
        inv[2 * n] = qpow(fac[2 * n] , mod - 2);
        for (int i = 2 * n - 1;i >= 0;i--) inv[i] = inv[i + 1] * (i + 1) % mod;
        int x , y;
        for (int i = 1;i < n;i++){
            cin >> x >> y;
            h[x].push_back(y);
            h[y].push_back(x);
        }
        dfs(1 , 0);
        for (int i = 1;i <= n;i++){
            for (int j : h[i]){
                if (j != up[i]){
                    e[i].push_back(j);
                    // cout << i << "->" << j << '\n';
                }
            }
        }
        solve(1);
        cout << ans % mod << '\n';
        memset(up , 0 , sizeof up);
        memset(sz , 0 , sizeof sz);
        memset(dfn , 0 , sizeof dfn);
        memset(fac , 0 , sizeof fac);
        memset(inv , 0 , sizeof inv);
        memset(f , 0 , sizeof f);
        memset(g , 0 , sizeof g);
        memset(tmp1 , 0 , sizeof tmp1);
        memset(tmp2 , 0 , sizeof tmp2);
        memset(tmp3 , 0 , sizeof tmp3);
        for (int i = 1;i <= n;i++){
            e[i].clear();
            h[i].clear();
        }
        n = cnt = ans = 0;
    }
    return 0;
}