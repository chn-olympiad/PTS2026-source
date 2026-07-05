#include<bits/stdc++.h>
#define ll long long
using namespace std;
template<typename T>void in(T &x){
    int f=1;char c=getchar();
    while((c<'0'||c>'9')&&c!='-') c=getchar();
    if(c=='-'){c=getchar();f=-1;}
    for(x=0;c>='0'&&c<='9';c=getchar()) x=x*10+c-'0';
    x*=f;
}
const int N=5005,mod=998244353;
int cid,T,n;
int sz[N],md[N],son[N],sum[N];
ll I[N];
ll dp[N][N],tmp[N],tmp2[N],tmp3[N],tmp4[N];
ll ans[N];
ll ksm(ll a,int b){ll res=1;for(;b;b>>=1,a=a*a%mod) if(b&1) res=res*a%mod;return res;}
struct edges{int to,next;}edge[2*N];int head[N],kk;
void insert(int a,int b){edge[++kk]=(edges){b,head[a]},head[a]=kk;}
void Con(int u,int v,int n,int m){
    int L=1;while(L<=m&&!dp[v][L]) L++;
    for(int i=0;i<=n;++i){
        ll s=dp[u][i];if(!s) continue;
        for(int j=L;j<=m;++j) tmp[i+j]+=s*dp[v][j]%mod;
    }
    for(int i=0;i<=n+m;++i) dp[u][i]=tmp[i]%mod,tmp[i]=0;
}
void dfs(int u,int fa){
    sz[u]=1,md[u]=1,son[u]=0,sum[u]=0;
    ans[u]=0,dp[u][0]=1;
    for(int i=head[u];i;i=edge[i].next){
        int v=edge[i].to;if(v==fa) continue;
        dfs(v,u);
        md[u]=max(md[u],md[v]+1),sz[u]+=sz[v];
        if(md[v]>md[son[u]]) son[u]=v;
    }
    if(sz[u]==1){dp[u][0]=0,dp[u][1]=1;return;}
    for(int i=head[u];i;i=edge[i].next){
        int v=edge[i].to;if(v==fa||v==son[u]) continue;
        Con(u,v,sum[u],md[v]),sum[u]+=md[v];
    }
    for(int i=0;i<=sum[u];++i){
        ll s=dp[u][i];if(!s) continue;
        for(int j=1;j<=md[son[u]];++j){
            ll x=s*dp[son[u]][j]%mod,y=x*I[i+j]%mod*j%mod;
            tmp[i+j]+=x;
            ans[son[u]]+=y,tmp2[j+1]+=y;
        }
    }
    sum[u]+=md[son[u]];
    for(int i=0;i<=sum[u];++i) dp[u][i]=tmp[i]%mod,tmp[i]=0;
    for(int i=head[u];i;i=edge[i].next){
        int v=edge[i].to;if(v==fa||v==son[u]) continue;
        int id=0;
        for(int j=1;j<=md[v];++j) if(dp[v][j]){id=j;break;}
        ll It=ksm(dp[v][id],mod-2);
        for(int j=0;j<=sum[u];++j) tmp4[j]=dp[u][j],tmp3[j]=0;
        for(int j=id;j<=sum[u];++j){
            tmp3[j-id]=tmp4[j]%mod*It%mod;
            ll x=tmp3[j-id];if(!x) continue;
            for(int k=id;k<=md[v];++k) tmp4[j-id+k]-=x*dp[v][k]%mod;
        }
        for(int i=0;i<=sum[u];++i){
            ll s=tmp3[i];if(!s) continue;
            for(int j=1;j<=md[v];++j){
                ll y=s*dp[v][j]%mod*I[i+j]%mod*j%mod;
                ans[v]+=y,tmp2[j+1]+=y;
            }
        }
    }
    memset(dp[u],0,sizeof(ll)*(sum[u]+1));
    for(int j=0;j<=md[u];++j) dp[u][j]=tmp2[j]%mod,tmp2[j]=0;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    in(cid),in(T);
    I[1]=1;for(int i=2;i<N;++i) I[i]=I[mod%i]*(mod-mod/i)%mod;
    while(T--){
        in(n);
        for(int i=1;i<=n;++i) head[i]=0;kk=0;
        for(int i=1,x,y;i<n;++i) in(x),in(y),insert(x,y),insert(y,x);
        dfs(1,0);
        ll an=0;
        for(int i=2;i<=n;++i) an+=(1-ans[i])%mod*sz[i]%mod;
        an=(an%mod+mod)%mod;
        printf("%lld\n",an);
        for(int i=1;i<=n;++i) for(int j=0;j<=sum[i]+1;++j) dp[i][j]=0;
    }
    return 0;
}