#include<bits/stdc++.h>
using namespace std;
using llt=long long;
const llt N=5010,mod=998244353;
llt id,n,T,dp[N][N],s[N],dep[N],as[N],us[N],tmp[N],ans[N],inv[N],Iv[N],out;
struct GRAPH
{
    llt head[N],to[N<<1],nxt[N<<1],siz;
    void add(llt st,llt ed){to[++siz]=ed,nxt[siz]=head[st],head[st]=siz;}
    void clear(){memset(head,0,sizeof(head)),siz=0;}
}G;
llt qpow(llt x,llt y)
{
    llt res=1;
    while(y)
    {
        if(y&1) res=res*x%mod;
        x=x*x%mod;y>>=1;
    }
    return res;
}
void dfs(llt now,llt fa)
{
    dp[now][0]=1;
    for(llt i=G.head[now];i;i=G.nxt[i])
    {
        if(G.to[i]==fa) continue;
        dfs(G.to[i],now);dep[now]=max(dep[G.to[i]],dep[now]);
        for(llt j=1;j<=dep[G.to[i]];j++) for(llt k=0;k<=s[now];k++)
            tmp[j+k]=(tmp[j+k]+dp[now][k]*dp[G.to[i]][j])%mod;
        s[now]+=s[G.to[i]];
        for(llt j=0;j<=s[now];j++) dp[now][j]=tmp[j],tmp[j]=0;
    }
    for(llt i=G.head[now];i;i=G.nxt[i])
    {
        if(G.to[i]==fa) continue;
        for(llt j=0;j<=s[now];j++) tmp[j]=dp[now][j];
        for(llt k=s[now]-s[G.to[i]];k>=0;k--) 
        {
            us[k]=tmp[k+dep[G.to[i]]]*Iv[G.to[i]]%mod;
            for(llt j=1;j<=dep[G.to[i]];j++) tmp[k+j]=(tmp[k+j]-us[k]*dp[G.to[i]][j]%mod+mod)%mod;
        }
        for(llt k=0;k<=s[now]-s[G.to[i]];k++)
            for(llt j=0;j<=dep[G.to[i]];j++)
            {
                as[j+1]=(as[j+1]+dp[G.to[i]][j]*us[k]%mod*j%mod*inv[j+k])%mod;
                ans[G.to[i]]=(ans[G.to[i]]+dp[G.to[i]][j]*us[k]%mod*k%mod*inv[j+k])%mod;
            }
        for(llt j=0;j<=s[now];j++) tmp[j]=us[j]=0;
    }
    s[now]++;dep[now]++;
    if(s[now]==1) dp[now][0]=0,dp[now][1]=1;
    else{for(llt i=0;i<=dep[now];i++) dp[now][i]=as[i],as[i]=0;}
    Iv[now]=qpow(dp[now][dep[now]],mod-2);
}
void calc(llt now,llt fa)
{
    ans[now]=(ans[now]+ans[fa])%mod;
    for(int i=G.head[now];i;i=G.nxt[i])
        calc(G.to[i],now);
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[1]=1;for(int i=2;i<N;i++) inv[i]=qpow(i,mod-2);
    scanf("%lld%lld",&id,&T);
    while(T--)
    {
        scanf("%lld",&n);
        for(llt i=1,u,v;i<n;i++) scanf("%lld%lld",&u,&v),G.add(u,v),G.add(v,u);
        dfs(1,1);for(int i=1;i<=n;i++) out=(out+ans[i]*s[i])%mod;
        printf("%lld\n",out);
        out=0;G.clear();memset(dp,0,sizeof(dp));memset(dep,0,sizeof(dep));memset(s,0,sizeof(s));memset(ans,0,sizeof(ans));
    }
    return 0;
}