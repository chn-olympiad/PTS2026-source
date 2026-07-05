#include<bits/stdc++.h>
using namespace std;
#define rint register int
#define MOD 998244353
#define N 12502500

int c,t,n,x,y,sz[5005],dp[5005][5005],f[12502505],g[12502505],fac[12502505],inv[12502505],res;
vector<int>e[5005],v[5005],vf,vg;
inline int add(rint x,rint y){
    x+=y;
    if(x>=MOD)x-=MOD;
    if(x<0)x+=MOD;
    return x;
}
inline int fast_pow(rint a,rint b){
    rint res=1;
    while(b){
        if(b&1)res=1ll*res*a%MOD;
        a=1ll*a*a%MOD;
        b>>=1;
    }
    return res;
}
inline void dfs(rint cur,rint fa){
    sz[cur]=1;
    for(auto y:e[cur]){
        if(y==fa)continue;
        dfs(y,cur);
        sz[cur]+=sz[y];
    }
    if(e[cur].size()==1){
        dp[cur][1]=1,v[cur].push_back(1);
        return ;
    }
    for(auto y:e[cur]){
        if(y==fa)continue;
        for(auto i:vf)f[i]=0;
        f[0]=1;
        vf.clear(),vf.push_back(0);
        for(auto x:e[cur]){
            if(x==fa||x==y)continue;
            for(auto i:v[x]){
                for(auto j:vf){
                    if(!g[j+i])vg.push_back(j+i);
                    g[j+i]=add(g[j+i],1ll*f[j]*dp[x][i]%MOD);
                }
            }
            for(auto i:vf)f[i]=0;
            for(auto i:vg)f[i]=g[i],g[i]=0;
            swap(vg,vf),vg.clear();
        }
        rint ans=0;
        for(auto i:v[y]){
            for(auto j:vf){
                rint w=1ll*f[j]*dp[y][i]%MOD*i%MOD*inv[j+i]%MOD;
                dp[cur][i+1]=add(dp[cur][i+1],w);
                ans=add(ans,w);
            }
        }
        res=add(res,1ll*sz[y]*(MOD+1-ans)%MOD);
    }
    for(rint i=0;i<=n;i++)if(dp[cur][i])v[cur].push_back(i);
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    fac[0]=1;
    for(rint i=1;i<=N;i++)fac[i]=1ll*fac[i-1]*i%MOD;
    inv[N]=fast_pow(fac[N],MOD-2);
    for(rint i=N-1;i>=1;i--)inv[i]=1ll*inv[i+1]*(i+1)%MOD;
    for(rint i=1;i<=N;i++)inv[i]=1ll*inv[i]*fac[i-1]%MOD;
    cin>>c>>t;
    while(t--){
        cin>>n;
        for(rint i=1;i<=n;i++)e[i].clear();
        for(rint i=1;i<n;i++){
            cin>>x>>y;
            e[x].push_back(y),e[y].push_back(x);
        }
        for(rint i=1;i<=n;i++){
            for(rint j=0;j<=n;j++)dp[i][j]=0;
            v[i].clear();
        }
        res=0;
        dfs(1,0);
        cout<<res<<"\n";
    }
    return 0;
}