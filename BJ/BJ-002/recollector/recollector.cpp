#include<bits/stdc++.h>
using namespace std;
const int N=5005;
const int mod=998244353;
int sz[N];
int dp[N][N];
int sum1[N][N],sum2[N][N];
int tp[N];
int inv[N];
inline int kuai(int a,int b){
    int res=1;
    while(b){
        if(b&1)res=1ll*res*a%mod;
        a=1ll*a*a%mod;
        b>>=1;
    }
    return res;
}
int h[N],to[2*N],nxt[2*N],cur;
inline void add(int u,int v){
    nxt[++cur]=h[u];
    to[cur]=v;
    h[u]=cur;
}
int ans[N];
int son[N],tot;
void dfs(int i,int fa){
    //cout<<i<<"\n";
    sz[i]=1;
    int p=0,st=0;
    for(int k=h[i];k;k=nxt[k]){
        int v=to[k];
        if(v==fa)continue;
        dfs(v,i);
        st=1;
    }
    if(!st){
        dp[i][1]=1;
        return;
    }
    tot=0;
    for(int k=h[i];k;k=nxt[k]){
        int v=to[k];
        if(v==fa)continue;
        son[++tot]=v;
    }
    sum1[0][0]=1;
    //cout<<i<<" "<<tot<<"\n";
    for(p=1;p<=tot;++p){
        int v=son[p];
     //   cout<<v<<" ";
        for(int j=sz[i];j>=0;--j){
            for(int k=1;k<=sz[v];++k){
                sum1[p][j+k]+=1ll*sum1[p-1][j]*dp[v][k]%mod;
                if(sum1[p][j+k]>=mod) sum1[p][j+k]-=mod;
            }
        }
        sz[i]+=sz[v];
    }
    //cout<<"\n";
    sum2[tot+1][0]=1;
    sz[i]=1;
    for(p=tot;p>=1;--p){
        int v=son[p];
        for(int j=sz[i];j>=0;--j){
            for(int k=1;k<=sz[v];++k){
                sum2[p][j+k]+=1ll*sum2[p+1][j]*dp[v][k]%mod;
                if(sum2[p][j+k]>=mod) sum2[p][j+k]-=mod;
            }
        }
        sz[i]+=sz[v];
    }
    for(int j=1;j<=sz[i];++j)dp[i][j]=0;
    int tmp=0;
    for(p=1;p<=tot;++p){
        int v=son[p];
        for(int j=tmp;j>=0;--j){
            for(int k=0;k<=sz[i]-sz[v]-j;++k){
                tp[j+k]+=1ll*sum1[p-1][j]*sum2[p+1][k]%mod;
                if(tp[j+k]>=mod)tp[j+k]-=mod;
            }
        }
        for(int j=0;j<=sz[i]-sz[v];++j){
            for(int k=0;k<=sz[v];++k){
                ans[v]+=1ll*dp[v][k]*tp[j]%mod*j%mod*inv[j+k]%mod;
                if(ans[v]>=mod)ans[v]-=mod;
                dp[i][k+1]+=1ll*dp[v][k]*tp[j]%mod*k%mod*inv[j+k]%mod;
                if(dp[i][k+1]>=mod)dp[i][k+1]-=mod;
            }
            tp[j]=0;
        }
        tmp+=sz[v];
    }
    for(int j=0;j<=tot+1;++j)
        for(int k=0;k<=sz[i];++k)
            sum1[j][k]=sum2[j][k]=0;
}
int res=0;
void dfs2(int i,int fa){
    ans[i]+=ans[fa];
    if(ans[i]>=mod)ans[i]-=mod;
    res+=ans[i];
    if(res>=mod)res-=mod;
    //cout<<i<<" "<<ans[i]<<"???\n";
    for(int k=h[i];k;k=nxt[k]){
        int v=to[k];
        if(v==fa)continue;
        dfs2(v,i);
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int c,t;
    cin>>c>>t;
    for(int i=1;i<=N-5;++i){
        inv[i]=kuai(i,mod-2);
        //if(i<=10)cout<<inv[i]<<" ";
    }
    //cout<<"\n";
    while(t--){
        int n;
        cin>>n;
        cur=0;
        for(int i=1;i<=n;++i)h[i]=0,ans[i]=0;
        for(int i=1;i<n;++i){
            int u,v;
            cin>>u>>v;
            add(u,v);
            add(v,u);
            /*g[u].emplace_back(v);
            g[v].emplace_back(u);*/
        }
        dfs(1,0);
        res=0;
        dfs2(1,0);
        cout<<res<<"\n";
    }
    return 0;
}

