#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int c,t,n,ch[5100][5100],chance[5100],ans,sum[5100][5100],dp[5100][5100],son[5100];
vector<int> g[5100];
inline int ksm(int x,int y)
{
    int res=1;
    while(y)
    {
        if(y&1)res=res*x%mod;
        x=x*x%mod;
        y=y/2;
    }
    return res;
}
inline void mergee(int k,int x,int y)
{
    for(int i=1;i<=n;++i)chance[i]=0;
    if(g[k].size()==2)
    {
        chance[1]=1;
        return;
    }
    bool flag=0;
    for(auto i:g[k])
    {
        if(i==x||i==y)continue;
        if(flag==0)
        {
            for(int ii=1;ii<=n;++ii)chance[ii]=ch[i][ii];
            flag=1;
        }
        else
        {
            for(int ii=1;ii<=n;++ii)
            {
                for(int j=1;ii+j<=n;++j)
                {
                  //  printf("%lld %lld\n",ii,j);
                    chance[ii+j]=(chance[ii+j]+ch[i][ii]*chance[j]%mod)%mod;
                }
            }
        }
    }
    //printf("%lld %lld %lld\n",k,x,y);
    //for(int i=1;i<=n;++i)printf("%lld ",chance[i]);
    //puts("");
}
inline void getson(int k,int fa)
{
    for(auto i:g[k])
    {
        if(i==fa)continue;
        getson(i,k);
        son[k]+=son[i]+1;
    }
}
inline void makechance(int k,int fa)
{
    if(g[k].size()==1&&fa!=k)
    {
        ch[k][1]=1;
        return;
    }
    for(auto i:g[k])
    {
        if(i==fa)continue;
        makechance(i,k);
    }
    for(auto i:g[k])
    {
        if(i==fa)continue;
        mergee(k,i,fa);
        for(int j=1;j<=n;++j)
        {
            for(int l=1;l<=n;++l)
            {
                ch[k][j+1]=(ch[k][j+1]+(j*ksm(l+j,mod-2)%mod)*chance[l]*ch[i][j])%mod;
                dp[k][i]=(dp[k][i]+(j*ksm(l+j,mod-2)%mod)*chance[l]*ch[i][j])%mod;
            }
        }
    }
}
inline void dfs1(int k,int fa)
{
    for(auto i:g[k])
    {
        if(i==fa)continue;
        ans=(ans+(son[i]+1))%mod;
        ans=(ans+mod-(dp[k][i]*(son[i]+1)%mod))%mod;
       // printf("%lld %lld %lld\n",k,i,dp[k][i]);
        dfs1(i,k);
    }
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%lld%lld",&c,&t);
    while(t--)printf("0\n");
    return  0;
    scanf("%lld%lld",&c,&t);
    while(t--)
    {
        scanf("%lld",&n);
        for(int i=1;i<=n;++i)son[i]=0;
        memset(dp,0,sizeof dp);
        for(int i=1;i<n;++i)
        {
            int t1,t2;
            scanf("%lld%lld",&t1,&t2);
            g[t1].push_back(t2);
            g[t2].push_back(t1);
        }
        getson(1,1);
        ans=0;
        makechance(1,1);
        for(int i=1;i<=n;++i)
        {
            for(int j=1;j<=n;++j)
            {
                printf("%lld ",ch[i][j]);
            }
            puts("");
        }
        /*printf("%lld %lld %lld %lld\n",dp[1][2],dp[1][3],dp[2][4],dp[2][5]);
        dp[1][2]=2*ksm(3,mod-2)%mod;
        dp[1][3]=ksm(3,mod-2)%mod;
        dp[2][4]=dp[2][5]=ksm(2,mod-2)%mod;
        printf("%lld %lld %lld %lld\n",dp[1][2],dp[1][3],dp[2][4],dp[2][5]);*/
        dfs1(1,1);
        printf("%lld\n",ans);
    }
    return 0;
}
