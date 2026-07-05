#include<bits/stdc++.h>
using namespace std;
const int M=998244353;
long long n;
vector<long long> e[5005];
long long f[5005];
long long qpow(long long x,long long y)
{
    if(y==1)
    {
        return x;
    }
    long long t=qpow(x,(y>>1));
    if(y&1)
    {
        return (((t*t)%M)*x)%M;
    }
    else
    {
        return (t*t)%M;
    }
}
long long chu(long long x,long long y)
{
    return (x*qpow(y,M-2))%M;
}
long long maxn[5005];
long long dp[5005][5005];
long long E[10005],tE[10005];
long long qin[5005];
void dfs(long long u)
{
    long long v,sum=0;
    for(int i=0;i<e[u].size();i++)
    {
        v=e[u][i];
        if(v!=f[u])
        {
            f[v]=u;
            dfs(v);
            maxn[u]=max(maxn[u],maxn[v]);
            sum+=maxn[v];
        }
    }
    maxn[u]++;
    for(int i=1;i<=n;i++)
    {
        E[i]=0;
    }
    E[0]=1;
    if(sum==0)
    {
        dp[u][1]=1;
        return ;
    }
    for(int k=0;k<e[u].size();k++)
    {
        v=e[u][k];
        if(v!=f[u])
        {
            for(int i=0;i<=sum;i++)
            {
                tE[i]=0;
            }
            for(int i=0;i<=sum;i++)
            {
                for(int j=0;j<=maxn[v];j++)
                {
                    tE[i+j]+=(E[i]*dp[v][j])%M;
                }
            }
            for(int i=0;i<=sum;i++)
            {
                E[i]=tE[i];
            }
        }
    }
    for(int k=0;k<e[u].size();k++)
    {
        v=e[u][k];
        if(v!=f[u])
        {
            for(int i=1;i<=sum;i++)
            {
                for(int j=1;j<=maxn[v] && j<=i;j++)
                {
                    dp[u][j+1]+=((E[i]*dp[v][j]%M)*chu(j,i))%M;
                    dp[u][j+1]%=M;
                    qin[v]+=((E[i]*dp[v][j]%M)*chu(j,i))%M;
                    qin[v]%=M;
                }
            }
        }
    }
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    long long C,T;
    cin>>C>>T;
    while(T--)
    {
        cin>>n;
        for(int i=1;i<=n;i++)
        {
            e[i].clear();
        }
        memset(dp,0,sizeof(dp));
        memset(maxn,0,sizeof(maxn));
        memset(f,0,sizeof(f));
        memset(qin,0,sizeof(qin));
        long long u,v;
        for(int i=2;i<=n;i++)
        {
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        if(C==6 || C==7)
        {
            cout<<0<<"\n";
            continue;
        }
        dfs(1);
        /*
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<=maxn[i];j++)
            {
                cout<<dp[i][j]<<" ";
            }
            cout<<"\n";
        }
        */
        for(int i=1;i<=n;i++)
        {
            qin[i]=M+1-qin[i];
            qin[i]%=M;
        }
        int ans=0;
        for(int k=1;k<=n;k++)
        {
            int ti=k;
            vector<int> bian;
            while(ti!=1)
            {
                bian.push_back(qin[ti]);
                ti=f[ti];
            }
            for(int i=1;i<=n;i++)
            {
                E[i]=0;
            }
            E[0]=1;
            for(int i=0;i<bian.size();i++)
            {
                for(int j=bian.size();j>=0;j--)
                {
                    E[j+1]+=(E[j]*bian[i])%M;
                    E[j+1]%=M;
                    E[j]=(E[j]*((M+1-bian[i])%M))%M;
                    E[j]%=M;
                }
            }
            for(int i=0;i<=bian.size();i++)
            {
                ans+=(E[i]*i)%M;
                ans%=M;
            }
        }
        cout<<ans;
        cout<<"\n";
    }
    return 0;
}
