#include<bits/stdc++.h>
using namespace std;
bool MBG;
#define vec vector
#define pb push_back
#define eb emplace_back
#define SZ(a) ((int)((a).size()))
#define all(a) (a).begin(),(a).end()
#define pii pair<int,int>
#define x first
#define y second
#define exc(e) if(e)continue;
#define stop(e) if(e)break;
#define ret(e) if(e)return;
#define deb(v) cerr<<#v<<'='<<(v)<<"; "
#define debl(v) cerr<<#v<<'='<<(v)<<";\n"
#define inf ((long long)1.1e18)
#define int long long
template<class T>bool Min(T &x,T y){return x>y?x=y,1:0;}
template<class T>bool Max(T &x,T y){return x<y?x=y,1:0;}
const int mod=998244353;
void Add(int &x,int y){x=x+y<mod?x+y:x+y-mod;} 
int fpm(int x,int y){int ans=1;for(;y;y>>=1,x=1ll*x*x%mod)if(y&1)ans=1ll*ans*x%mod;return ans;}
int C;


int iv[5010];
int n;
vec<int> g[5010];
int len[5010],ch[5010];
int dp[5010][5010];

int DP[5010],ndp[5010];
int E[5010];
void dfs(int u,int fa){
    len[u]=1;
    ch[u]=0;
    for(auto v:g[u]){
        exc(v==fa);
        dfs(v,u);
        if(Max(len[u],len[v]+1))ch[u]=v;
    }
    if(!ch[u]){
        dp[u][1]=1;
        return;
    }
    vec<int> S;
    for(auto v:g[u]){
        exc(v==fa);
        if(v!=ch[u])S.eb(v);
    }
    S.eb(ch[u]);
    memset(DP,0,sizeof DP);
    DP[0]=1;
    int sum=0;
    for(auto v:S){
        if(v==ch[u]){
            for(int lv=1;lv<=len[v];lv++){
                exc(!dp[v][lv]);
                int s=dp[v][lv]*lv%mod;
                for(int l=0;l<=sum;l++){
                    exc(!DP[l]);
                    int x=DP[l]*s%mod*iv[l+lv]%mod;
                    Add(dp[u][lv+1],x);
                    Add(E[v],x);
                }
            }
        }
        memset(ndp,0,sizeof ndp);
        for(int i=0;i<=sum;i++){
            for(int j=1;j<=len[v];j++){
                (ndp[i+j]+=DP[i]*dp[v][j])%=mod;
            }
        }
        sum+=len[v];
        memcpy(DP,ndp,sizeof DP);
    }
    for(auto v:S){
        exc(v==ch[u]);
        int t=1;
        while(!dp[v][t])++t;

        for(int i=0;i<=sum-t;i++){
            ndp[i]=DP[i+t];
        }
        int ivt=fpm(dp[v][t],mod-2);
        for(int i=0;i<=sum-t;i++){
            for(int j=1;j<=min(i,len[v]-t);j++){
                (ndp[i]+=(mod-ndp[i-j])*dp[v][j+t])%=mod;
            }
            (ndp[i]*=ivt)%=mod;
        }
    for(int lv=1;lv<=len[v];lv++){
        exc(!dp[v][lv]);
            int s=dp[v][lv]*lv%mod;
            for(int l=0;l<=sum-len[v];l++){
                exc(!ndp[l]);
                int x=ndp[l]*s%mod*iv[l+lv]%mod;
                Add(dp[u][lv+1],x);
                Add(E[v],x);
            }
        }
    }
}
int ans;
void dfs2(int u,int fa,int s){
    Add(ans,s);
    for(auto v:g[u]){
        exc(v==fa);
        dfs2(v,u,(s+mod+1-E[v])%mod);
    }
}
void work(){
    cin>>n;
    for(int i=1;i<=n;i++)g[i].clear();
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        g[u].eb(v),g[v].eb(u);
    }
    for(int i=1;i<=n;i++){
        iv[i]=fpm(i,mod-2);
    }
    memset(E,0,sizeof E);
    memset(dp,0,sizeof dp);
    ans=0;
    dfs(1,0);
    dfs2(1,0,0);
    cout<<ans<<'\n';
}
bool MED;
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int T=1;cin>>C>>T;while(T--)work();
    // cerr<<"memory: "<<abs(&MBG-&MED)/1048576.0<<" MB;\n";
}
