#include<bits/stdc++.h>
#define int long long
const int mod=998244353;
using namespace std;
int n;
int ksm(int a,int b){
    int ans;
    ans=1;
    while(b){
        if(b&1){
            ans*=a;
            ans%=mod;
        }
        a*=a;
        a%=mod;
        b>>=1;
    }
    return ans;
}
int ny[10009];
vector<int> s[10009];
int fa[10009];
int p[10009];
int sz[10009];
vector<int> dp[10009];
int a[10009];//S
int b[10009];//ls
int c[10009];
int d[10009];
void dfs(int t){
    sz[t]=1;
    int ma;
    ma=0;
    for(auto v:s[t]){
        if(v!=fa[t]){
            fa[v]=t;
            dfs(v);
            sz[t]+=sz[v];
            ma=max(ma,(int)dp[v].size());
        }
    }
    ma++;
    ma=max(ma,2ll);
    while(ma--){
        dp[t].push_back(0);
    }
    for(int i=0;i<=sz[t];i++){
        a[i]=0;
    }
    a[0]=1;
    int inn;
    inn=0;
    for(auto v:s[t]){
        if(v==fa[t]){
            continue;
        }
        for(int i=0;i<=inn+dp[v].size();i++){
            b[i]=0;
        }
        for(int i=0;i<=inn;i++){
            for(int j=0;j<dp[v].size();j++){
                b[i+j]+=a[i]*dp[v][j]%mod;
                b[i+j]%=mod;
            }
        }
        inn+=dp[v].size();
        for(int i=0;i<=inn;i++){
            a[i]=b[i];
        }
    }
    bool fl;
    fl=0;
    for(auto v:s[t]){
        if(v==fa[t]){
            continue;
        }
        fl=1;
        for(int i=0;i<=inn;i++){
            b[i]=a[i];
            c[i]=0;
        }
        int l;
        l=dp[v].size()-1;
        for(int i=0;i<=l;i++){
            d[i]=dp[v][i];
        }
        int g;
        g=ksm(d[l],mod-2);
        for(int i=inn;i>=l;i--){
            int gs;
            gs=b[i]*g%mod;
            c[i-l]+=gs;
            c[i-l]%=mod;
            for(int j=l;j>=0;j--){
                b[i-l+j]=(b[i-l+j]-gs*d[j]%mod+mod)%mod;
            }
        }
        for(int i=0;i<=inn-l;i++){
            for(int j=0;j<=l;j++){
                dp[t][j+1]+=d[j]*c[i]%mod*ny[i+j]%mod*j%mod;
                dp[t][j+1]%=mod;
                p[v]+=d[j]*c[i]%mod*ny[i+j]%mod*j%mod;
                p[v]%=mod;
            }
        }
    }
    if(!fl){
        dp[t][1]=1;
    }
}
void _main(){
    cin>>n;
    for(int i=1;i<=n;i++){
        s[i].clear();
        fa[i]=p[i]=0;
        sz[i]=0;
        dp[i].clear();
    }
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        s[u].push_back(v),s[v].push_back(u);
    }
    dfs(1);//heavy
    int ans;
    ans=0;
    for(int i=2;i<=n;i++){
        p[i]=(1-p[i]+mod)%mod;
        ans+=p[i]*sz[i];
        ans%=mod;
    }
    cout<<ans<<endl;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    std::ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    ny[1]=1;
    for(int i=1;i<=10000;i++){
        ny[i]=ksm(i,mod-2);
    }
    int c,t;
    cin>>c>>t;
    while(t--){
        _main();
    }
    return 0;
}
