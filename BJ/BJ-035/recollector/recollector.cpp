#include<bits/stdc++.h>
using namespace std;
const int N=5000+5;
const long long p=998244353;
long long dp[N][N],f[N],g[N],sz[N],dep[N],ans;
vector<int> v[N];
int n;
void print(long long x)
{
    for(long long i=2;;i++)
    {
        if(x*i%p<=100)
        {
            cout<<x*i%p<<'/'<<i<<endl;
            return;
        }
    }
}
long long my_pow(long long x,long long y)
{
    long long ans=1;
    while(y)
    {
        if(y&1)ans*=x,ans%=p;
        x*=x;
        x%=p;
        y>>=1;
    }
    return ans;
}
long long inv(long long x){return my_pow(x,p-2);}
void dfs(int x,int lst)
{
    sz[x]=1;
    dep[x]=1;
    if(v[x].size()==1&&x!=1)
    {
        dp[x][1]=1;
        return;
    }
    for(int y:v[x])
    {
        if(y!=lst)
        {
            dfs(y,x);
            sz[x]+=sz[y];
            dep[x]=max(dep[x],dep[y]+1);
        }
    }
    if(v[x].size()==2&&x!=1||v[x].size()==1&&x==1)
    {
        for(int y:v[x])
        {
            if(y!=lst)
            {
                for(int i=2;i<=dep[x];i++)dp[x][i]=dp[y][i-1];
            }
        }
        return;
    }
    for(int y:v[x])
    {
        if(y==lst)continue;
        int flag=0;
        for(int z:v[x])
        {
            if(z==lst||z==y)continue;
            if(!flag)
            {
                for(int i=1;i<=sz[x];i++)f[i]=0;
                for(int i=1;i<=dep[z];i++)f[i]=dp[z][i];
                flag=1;
                continue;
            }
            for(int i=1;i<=sz[x];i++)g[i]=f[i];
            for(int i=1;i<=sz[x];i++)f[i]=0;
            for(int i=1;i<=sz[x];i++)
            {
                if(g[i]==0)continue;
                for(int j=1;j<=dep[z];j++)
                {
                    if(dp[z][j]==0)continue;
//                    printf("z=%d,i=%d,j=%d,g[i]=%lld,dp[z][j]=%lld\n",z,i,j,g[i],dp[z][j]);
                    f[i+j]+=g[i]*dp[z][j]%p;
                    f[i+j]%=p;
                }
            }
        }
//        for(int i=1;i<=sz[x];i++)
//        {
//            if(f[i]==0)continue;
//            cout<<"y="<<y<<','<<"f:"<<i<<' ';
//            print(f[i]);
//        }
        long long w=0;
        for(int i=1;i<=dep[y];i++)
        {
            if(dp[y][i]==0)continue;
            for(int j=1;j<=sz[x];j++)
            {
                if(f[j]==0)continue;
                dp[x][i+1]+=dp[y][i]*f[j]%p*i%p*inv(i+j)%p;
                dp[x][i+1]%=p;
                w+=dp[y][i]*f[j]%p*i%p*inv(i+j)%p;
                w%=p;
            }
//            cout<<"nw:"<<x<<' '<<i+1<<' '<<y<<' ';
//            print(dp[x][i+1]);
        }
        ans+=(1ll-w+p)*sz[y]%p;
        ans%=p;
    }
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t;
    cin>>c>>t;
    int x,y;
    while(t--)
    {
        scanf("%d",&n);
        if(n==1)
        {
            puts("0");
            continue;
        }
        for(int i=1;i<=n;i++)v[i].clear();
        for(int i=1;i<n;i++)
        {
            scanf("%d%d",&x,&y);
            v[x].push_back(y);
            v[y].push_back(x);
        }
        for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)dp[i][j]=0;
        ans=0;
        dfs(1,0);
        printf("%lld\n",ans);
    }
    return 0;
}
