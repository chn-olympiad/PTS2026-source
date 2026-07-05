#include <iostream>
#include <vector>
using namespace std;
int c, t;
int n;
const int N = 5e3 + 5;

const int mod = 998244353;
//gan jue shao wei xie cuo yi dian fu za du jiu jia le
vector<int> ve[N];
long long dp[N][N];//i dian,chang du wei j de gai lv
long long invv[N][N];
long long inv[N];
int si[N];
int ind;
long long dp2[2][N];//shen du he wei j de gai lv
long long f[N];//lian jie fu qing de gai lv
long long qpow(long long a, int b){
    long long res = 1;
    while(b){
        if(b & 1){
            res *= a;
            res %= mod;
        }
        a *= a;
        a %= mod;
        b >>= 1;
    }
    return res;
}
long long inV(long long a){
    if(!a) return 0;
    return qpow(a, mod - 2);
}
void bag(int x, int fa){
    int sumsi = 0;
    ind = 0;
    for(int i = 0;i <= 1;i++){
        for(int j = 1;j <= n;j++){
            dp2[i][j] = 0;
        }
    }
    dp2[0][0] = 1;
    for(int v : ve[x]){
        if(v == fa) continue;
        int xxx = ((++ind) & 1);
        for(int j = 0;j <= sumsi + si[v];j++){
            dp2[xxx][j] = 0;
        }
        for(int l = 0;l <= si[v];l++){
            if(dp[v][l] == 0) continue;
            for(int j = 0;j <= sumsi;j++){
                if(dp2[xxx ^ 1][j] == 0) continue;
                dp2[xxx][j + l] += dp2[xxx ^ 1][j] * dp[v][l] % mod;
                dp2[xxx][j + l] %= mod;
            }
        }
        sumsi += si[v];
    }
}
long long dp3[N];//lin shi shu zu,biao shi shan diao yi ge hou de da an
long long dp4[N];
void del(int nnn, int v, int sumsi){//wc ke shan bei bao zen me xie???
    for(int j = 0;j <= sumsi;j++){
        dp4[j] = dp2[nnn][j];
    }
    int fir = -1;
    for(int j = 0;j <= si[v];j++){
        if(dp[v][j]){
            fir = j;
            break;
        }
    }
    if(fir == -1){
        for(int j = 0;j <= sumsi;j++){
            dp3[j] = dp4[j];
        }
        return;
    }
    for(int j = 0;j <= sumsi - si[v];j++){
        dp3[j] = dp4[j + fir] * invv[v][fir] % mod;
        if(dp3[j] == 0) continue;
        for(int l = fir;l <= si[v];l++){
            if(dp[v][l] == 0) continue;
            dp4[j + l] -= dp3[j] * dp[v][l];
            dp4[j + l] = (dp4[j + l] % mod + mod) % mod;
        }
    }
}
void dfs1(int x, int fa){
    si[x] = 1;
    for(int v : ve[x]){
        if(v == fa) continue;
        dfs1(v, x);
        si[x] += si[v];
    }
    if(si[x] == 1){
        dp[x][1] = invv[x][1] = 1;
        return;
    }
    bag(x, fa);
    int nnn = (ve[x].size() - (x != 1)) % 2;
    for(int v : ve[x]){
        if(v == fa) continue;
        del(nnn, v, si[x]);
        for(int j = 1;j <= si[v];j++){
            if(dp[v][j] == 0) continue;
            for(int l = 0;l <= si[x] - si[v];l++){
                if(dp3[l] == 0) continue;
                long long p = inv[j + l] * j % mod * dp[v][j] % mod * dp3[l] % mod;
                f[v] += p;
                f[v] %= mod;
                dp[x][j + 1] += p;
                dp[x][j + 1] %= mod;
            }
        }
    }
    for(int j = 0;j <= si[x];j++){
        invv[x][j] = inV(dp[x][j]);
    }
}
long long ans;
void dfs2(int x, int fa){
    for(int v : ve[x]){
        if(v == fa) continue;
        ans += (1 - f[v] + mod) * si[v] % mod;
        ans %= mod;
        dfs2(v, x);
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> c >> t;
    for(int i = 1;i <= 5000;i++){
        inv[i] = inV(i);
    }
    while(t--){
        cin >> n;
        for(int i = 1;i < n;i++){
            int u, v;
            cin >> u >> v;
            ve[u].push_back(v);
            ve[v].push_back(u);
        }
        dfs1(1, -1);
        ans = 0;
        dfs2(1, -1);
        cout << ans << '\n';
        for(int i = 1;i <= n;i++){
            for(int j = 1;j <= si[i];j++){
                dp[i][j] = invv[i][j] = 0;
            }
            f[i] = 0;
            ve[i].clear();
        }
    }
    return 0;
}
