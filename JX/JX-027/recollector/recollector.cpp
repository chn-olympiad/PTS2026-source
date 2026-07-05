#include <bits/stdc++.h>

using namespace std;
#define int long long
const int mod = 998244353;
const int N = 2010;
int t,c;
struct node{
    int t,nex,val;
}e[N << 1];
int dp[N][N],sum1[N][N],sum2[N][N];
int head[N],tot,n,dep[N],summ[N],maxn[N],minn[N],siz[N],ans;
void add(int x,int y){
    e[++tot].t = y;
    e[tot].nex = head[x];
    head[x] = tot;
}
int qpw(int x,int k){
    int ans = 1;
    while(k){
        if (k&1) ans*=x,ans%=mod;
        x*=x,x%=mod;
        k >>= 1;
    }
    return ans;
}
void dfs(int x,int fa){
    //dep[x] = dep[fa] + 1;
    int son = 0;
    maxn[x] = 1;
    minn[x] = 2e9;
    siz[x] = 1;
    for (int i = head[x]; i ; i = e[i].nex){
        int v = e[i].t;
        if (v == fa) continue;
        dfs(v,x);
        son++;
        siz[x]+=siz[v];
        maxn[x] = max(maxn[x],maxn[v] + 1);
        minn[x] = min(minn[x],minn[v] + 1);
    }
    if (minn[x] == 2e9) minn[x] = 1;
    if (son == 0){
        dp[x][1] = 1;
        return ;
    }
   // cout << x << '\n';
    for (int i = head[x]; i ; i = e[i].nex){
        int v = e[i].t;
        if (v == fa) continue;
        memset(sum1[x],0,sizeof(sum1[x]));
        sum1[x][0] = 1;
        son = 0;
        summ[x] = 0;
      //  cout << v << ' ';
        for (int j = head[x]; j ; j = e[j].nex){
            int vv = e[j].t;
            if (vv == fa || vv == v) continue;
            son+=minn[vv];
            summ[x]+=maxn[vv];
            memcpy(sum2[x],sum1[x],sizeof(sum1[x]));
            memset(sum1[x],0,sizeof(sum1[x]));
            for (int k = summ[x]; k >= son; k--){
                for (int s = minn[vv]; s <= min(maxn[vv],k); s++){
                    sum1[x][k] = (sum1[x][k] + sum2[x][k - s]*dp[vv][s]%mod)%mod;
                //    if (x == 1 && v == 2) cout << dp[vv][s] << " ";
                }
            }
        }
        e[i].val = 1;
        int summm = 0;
      //  if (x == 1 && v == 2) cout << son << " " << sum1[x][1] << '\n';
         for (int j = minn[v]; j <= maxn[v]; j++){
            for (int k = son; k <= summ[x]; k++){
                dp[x][j + 1] = (dp[x][j + 1] + sum1[x][k]*dp[v][j]%mod*j%mod*qpw(j + k,mod - 2)%mod)%mod;
                summm = (summm + sum1[x][k]*dp[v][j]%mod*j%mod*qpw(j + k,mod - 2)%mod)%mod;
              //  e[i].val = (e[i].val + (1 - sum1[x][k]*dp[v][j]%mod*j%mod*qpw(j + k,mod - 2)%mod + mod)%mod)%mod;
             //   if (v == 19) cout << dp[x][j + 1] << " " << sum1[x][k] << " " << k << " " << j << " " << qpw(j + k,mod - 2) <<" " << e[i].val << 3*qpw(4,mod - 2)%mod <<  '\n';
            }
        }
        e[i].val = (1 - summm + mod)%mod;
     //   cout << v << " " << e[i].val <<" " << 55*qpw(72,mod - 2)%mod << '\n';
    }
   // cout << '\n';
  // cout << x << '\n';
   // for (int i = minn[x]; i <= maxn[x]; i++) cout << dp[x][i] << " ";
   // cout << '\n';
    //if (x == 2) cout << dp[x][2] << '\n';
   // cout << x << " " << maxn[x] << " " << minn[x] << '\n';
}
void dfs2(int x,int fa){
    for (int i = head[x]; i ; i = e[i].nex){
        int v = e[i].t;
        if (v == fa) continue;
        ans = (ans + e[i].val*siz[v]%mod)%mod;
        dfs2(v,x);
    }
}
void solve(){
    tot = 0;
    memset(sum1,0,sizeof(sum1));
    memset(dp,0,sizeof(dp));
    memset(head,0,sizeof(head));
    ans = 0;
    cin >> n;
    for (int i = 1; i <= n - 1; i++){
        int u,v;
        cin >> u >> v;
        add(u,v),add(v,u);
    }
    dfs(1,0);
    dfs2(1,0);
    cout << ans << '\n';
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
   cin >> c >> t;
   while(t--){
    solve();
   }
    return 0;
}
