#include<iostream>
#include<vector>
using namespace std;
using ll=long long;
const int MAXN=5005;
const int mod=998244353;
ll inv[MAXN];
int n;
int dep[MAXN];
int sz[MAXN];
vector<int> G[MAXN];
ll dp[MAXN][MAXN];
ll tmp[MAXN];
// ll tmp1[MAXN][MAXN],tt[MAXN];
ll s[MAXN];
void dfs(int u,int fa){
    dep[u]=1;
    sz[u]=1;
    for(int i=1;i<=n;i++){
        tmp[i]=0;
        // for(int j=1;j<=n;j++){
        //     tmp1[i][j]=0;
        // }
    }
    if(G[u].size()==1&&G[u][0]==fa){
        dp[u][1]=1;
        return;
    }
    for(int v:G[u]){
        if(v==fa){
            continue;
        }
        dfs(v,u);
        // for(int i=1;i<=sz[u];i++){
        //     for(int j=1;j<=sz[v];j++){
        //         tmp[i+j]=(tmp[i+j]+tmp[i]*dp[v][j])%mod;
        //     }
        //     tmp[i]=0;
        // }
        // dep[u]=max(dep[u],dep[v]+1);
        // sz[u]+=sz[v];
        // for(int i=1;i<=sz[u];i++){
        //     for(int j=1;j<=sz[v];j++){
        //         tmp1[v][i+j]=(tmp[i+j]+tmp[i]*dp[v][j])%mod;
        //     }
        //     tmp[i]=0;
        // }
        dep[u]=max(dep[u],dep[v]+1);
        // sz[u]+=sz[v];
    }
    // for(int k=G[u].size()-1;k>=0;k--){
    //     int v=G[u][k];
    // }
    for(int v:G[u]){
        if(v==fa){
            continue;
        }
        for(int i=1;i<=n;i++){
            tmp[i]=0;
        }
        tmp[0]=1;
        sz[u]=1;
        for(int v1:G[u]){
            if(v1==fa||v1==v){
                continue;
            }
            for(int i=sz[u];i>=0;i--){
                for(int j=1;j<=sz[v1];j++){
                    // cerr<<"zhuanyi:"<<i<<" "<<j<<" "<<tmp[i]<<" "<<dp[v1][j]<<"\n";
                    tmp[i+j]=(tmp[i+j]+tmp[i]*dp[v1][j])%mod;
                }
                tmp[i]=0;
            }
            // for(int k=0;k<=sz[u];k++){
            //     cerr<<"tmp:"<<u<<" "<<v<<" "<<v1<<" "<<k<<" "<<tmp[k]<<"\n";
            // }
            sz[u]+=sz[v1];
        }
        // for(int k=0;k<=sz[u];k++){
        //     cerr<<"tmp:"<<u<<" "<<v<<" "<<k<<" "<<tmp[k]<<"\n";
        // }
        for(int i=1;i<=dep[v];i++){
            for(int j=0;j<=sz[u];j++){
                // if(dp[v][i]*tmp[j]!=0){
                //     cerr<<u<<" "<<v<<" "<<i<<" "<<j<<" "<<dp[v][i]<<" "<<tmp[j]<<" "<<(dp[v][i]*tmp[j]%mod)*(i*inv[i+j]%mod)%mod<<"\n";
                // }
                dp[u][i+1]=(dp[u][i+1]+(dp[v][i]*tmp[j]%mod)*(i*inv[i+j]%mod)%mod)%mod;
                s[v]=(s[v]+(dp[v][i]*tmp[j]%mod)*(i*inv[i+j]%mod)%mod)%mod;
            }
        }
    }
    sz[u]=1;
    for(int v:G[u]){
        if(v==fa){
            continue;
        }
        sz[u]+=sz[v];
    }
    // for(int i=0;i<=sz[u];i++){
    //     cerr<<"dp:"<<u<<" "<<i<<" "<<dp[u][i]<<"\n";
    // }
    // cerr<<"sz:"<<u<<" "<<sz[u]<<"\n";
}
void solve(){
    int u,v;
    scanf("%d",&n);
    for(int i=1;i<=n;i++){
        G[i].clear();
        s[i]=0;
        for(int j=1;j<=n;j++){
            dp[i][j]=0;
        }
    }
    for(int i=1;i<n;i++){
        scanf("%d %d",&u,&v);
        G[u].push_back(v);
        G[v].push_back(u);
    }
    dfs(1,0);
    ll ans=0;
    for(int i=2;i<=n;i++){
        // cerr<<"s["<<i<<"]:"<<s[i]<<"\n";
        ans=(ans+(1-s[i]+mod)*sz[i])%mod;
    }
    printf("%lld\n",ans);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,T;
    scanf("%d %d",&c,&T);
    inv[0]=inv[1]=1;
    for(int i=2;i<MAXN;i++){
        inv[i]=(-(mod/i)*inv[mod%i]%mod+mod)%mod;
    }
    // cerr<<1*inv[5]%mod<<" "<<2*inv[5]%mod<<"\n";
    while(T--){
        solve();
    }
    return 0;
}
