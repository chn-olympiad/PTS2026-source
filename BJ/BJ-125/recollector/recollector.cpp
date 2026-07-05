#include<bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long ksm(long long a,int n){
    long long ans = 1;
    while(n){
        if(n & 1){
            ans = ans * a % mod;
        }
        a = a * a % mod;
        n >>= 1;
    }
    return ans;
}
long long jc[100005],ny[100005],ny2[100005];
long long dp[5005][5005],tmp2[5005];
int n,tmp[5005],tmp3[5005],tmp4[5005],siz[5005],d[5005];
vector<int> b[5005];
long long ans;
void dfs(int x,int fa){
    siz[x] = 1;
    d[x] = b[x].size();
    for(int i = 0;i < d[x];i++){
        if(b[x][i] == fa){
            continue;
        }
        dfs(b[x][i],x);
        siz[x] += siz[b[x][i]];
    }
    for(int i = 0;i <= siz[x];i++){
        tmp[i] = 0;
        tmp2[i] = 0;
        tmp3[i] = 0;
        tmp4[i] = 0;
    }
    tmp[0] = 1;
    siz[x] = 1;
    for(int i = 0;i < d[x];i++){
        if(b[x][i] == fa){
            continue;
        }
        for(int j = siz[x];j >= 0;j--){
            for(int k = siz[b[x][i]];k >= 1;k--){
                tmp4[j + k] += (tmp[j] * 1ll * siz[b[x][i]] % mod * k % mod + tmp3[j]) * dp[b[x][i]][k] % mod;
                tmp2[j + k] += tmp[j] * 1ll * dp[b[x][i]][k] % mod;
                tmp2[j + k] %= mod;
                tmp4[j + k] %= mod;
            }
        }
        siz[x] += siz[b[x][i]];
        for(int j = 0;j <= siz[x];j++){
            tmp[j] = tmp2[j];
            tmp2[j] = 0;
            tmp3[j] = tmp4[j];
            tmp4[j] = 0;
        }
    }
    ans += (siz[x] - 1);
    for(int i = 1;i <= siz[x];i++){
        ans -= tmp3[i] * ny2[i] % mod;
        ans %= mod;
        ans = (ans + mod) % mod;
        dp[x][i] = 0;
    }
    for(int i = 0;i < d[x];i++){
        if(b[x][i] == fa){
            continue;
        }
        for(int j = 0;j <= siz[x];j++){
            tmp2[j] = tmp[j];
        }
        int tmpp = 0;
        while(!dp[b[x][i]][tmpp]){
            tmpp++;
        }
        long long tmpp2 = ksm(dp[b[x][i]][tmpp],mod - 2);
        for(int j = 0;j <= siz[x] - siz[b[x][i]] - 1;j++){
            tmp2[j] = tmp2[j + tmpp] * tmpp2 % mod;
            for(int k = 1;k <= siz[b[x][i]];k++){
                tmp2[k + j] -= tmp2[j] * dp[b[x][i]][k] % mod;
                tmp2[k + j] %= mod;
            }
        }
        for(int j = 0;j <= siz[x] - siz[b[x][i]] - 1;j++){
            for(int k = 1;k <= siz[b[x][i]];k++){
                dp[x][k + 1] = (dp[x][k + 1] + tmp2[j] * dp[b[x][i]][k] % mod * k % mod * ny2[j + k]) % mod;
            }
        }
        //cout << '\n';
    }
    if(siz[x] == 1){
        dp[x][1] = 1;
    }
    for(int i = 1;i <= siz[x];i++){
        //cout << dp[x][i] << " ";
    }
    //cout << '\n';
    //cout << '\n';
    //cout << '\n';
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    jc[0] = ny[0] =1;
    for(int i = 1;i <= 100000;i++){
        jc[i] = jc[i - 1] * i % mod;
    }
    ny[100000] = ksm(jc[100000],mod - 2);
    for(int i = 99999;i > 0;i--){
        ny[i] = ny[i + 1] * (i + 1) % mod;
    }
    for(int i = 1;i <= 100000;i++){
        ny2[i] = ny[i] * jc[i - 1] % mod;
    }
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int t,c;
    cin >> c;
    cin >> t;
    //cout << t;
    //return 0;
    while(t--){
        cin >> n;
        ans = 0;
        for(int i = 1;i < n;i++){
            int u,v;
            cin >> u >> v;
            b[u].push_back(v);
            b[v].push_back(u);
        }
        dfs(1,0);
        cout << ans << '\n';
        for(int i = 1;i <= n;i++){
            b[i].clear();
        }
    }
    return 0;
}
