#include <bits/stdc++.h>
using namespace std;
#define int long long
#define M 998244353
int inv[5010],dp[5010][5010],sz[5010],tmp[5010],ans;
int pre[5010][5010],psz[5010],ssz[5010],tmp2[5010],nxt[5010][5010];
vector <int> vc[5010];
int Pow(int a,int n){
    int ans=1;
    while (n){
        if (n&1) ans=ans*a%M;
        a=a*a%M; n>>=1;
    }
    return ans;
}
void dfs(int id,int f){
    sz[id]=1; int vis=0;
    dp[id][0]=1;
    vector <int> tmpp;
    for (auto x:vc[id]) if (x!=f) tmpp.push_back(x);
    vc[id]=tmpp;
    for (auto x:vc[id]){
        if (x==f) continue;
        dfs(x,id); vis=1;
        for (int i=0; i<=sz[x]+sz[id]; i++) tmp[i]=0;
        for (int i=sz[x]; i>=1; i--){
            for (int j=sz[id]; j>=0; j--){
                tmp[i+j]+=dp[x][i]*dp[id][j]; tmp[i+j]%=M;
            }
        }
        for (int i=0; i<=sz[x]+sz[id]; i++) dp[id][i]=tmp[i],pre[x][i]=tmp[i];
        sz[id]+=sz[x];psz[x]=sz[id];
    }
    memset(dp[id],0,sizeof(dp[id])); dp[id][0]=1;
    reverse(vc[id].begin(),vc[id].end()); sz[id]=1;
    for (auto x:vc[id]){
        if (x==f) continue; vis=1;
        for (int i=0; i<=sz[x]+sz[id]; i++) tmp[i]=0;
        for (int i=sz[x]; i>=1; i--){
            for (int j=sz[id]; j>=0; j--){
                tmp[i+j]+=dp[x][i]*dp[id][j]; tmp[i+j]%=M;
            }
        }
        for (int i=0; i<=sz[x]+sz[id]; i++) dp[id][i]=tmp[i],nxt[x][i]=tmp[i];
        sz[id]+=sz[x];ssz[x]=sz[id];
    }
    pre[0][0]=nxt[0][0]=1;
    memset(tmp2,0,sizeof(tmp2));
    for (int i=0; i<vc[id].size(); i++){
        memset(tmp,0,sizeof(tmp));
        int L=(i==0?0:vc[id][i-1]);
        int R=(i==vc[id].size()-1?0:vc[id][i+1]);
        int x=vc[id][i];
        for (int j=0; j<=ssz[L]; j++){
            for (int k=0; k<=psz[R]; k++){
                tmp[j+k]=(tmp[j+k]+pre[R][k]*nxt[L][j])%M;
            }
        }
        for (int j=0; j<=sz[x]; j++){
            for (int k=0; k<=ssz[L]+psz[R]; k++){
                int gl=tmp[k]*dp[x][j]%M*j%M*inv[j+k]%M;
                ans=(ans+(sz[id]-sz[x]-1)*gl)%M;
                tmp2[j+1]+=gl; tmp2[j+1]%=M;
            }
        }
    }
    for (int i=0; i<=sz[id]; i++) dp[id][i]=tmp2[i];
    if (!vis) dp[id][1]=1;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int c,t; cin>>c>>t;
    for (int i=1; i<=5000; i++){
        inv[i]=Pow(i,M-2);
    }
    while (t--){
        int n; cin>>n;
        for (int i=1; i<=n; i++){
            vc[i].clear();
            memset(dp[i],0,sizeof(dp[i]));
        }
        for (int i=1; i<n; i++){
            int u,v; cin>>u>>v;
            vc[u].push_back(v);
            vc[v].push_back(u);
        }
        ans=0; dfs(1,0);
        cout<<ans<<"\n";
    }
}
