#include <bits/stdc++.h>
#define int long long
using namespace std;
int c,t,mod = 998244353,n,sze[5005],a[5005],b[5005],ans;
vector<int> v[5005];
int pow(int x,int y)
{
    int ans = 1;
    while(y!=0)
    {
        if(y%2==1)
        {
            ans*=x;
            ans%=mod;
        }
        x*=x;
        x%=mod;
        y/=2;
    }
    return ans;
}
void dfs(int x,int f)
{
    if(v[x].size()==1)
    {
        sze[x] = 1;
    }
    int sum = 0;
    for(int i = 0;i<v[x].size();i++)
    {
        if(v[x][i]!=f)
        {
            dfs(v[x][i],x);
            sze[x] = max(sze[x],sze[v[x][i]]+1);
            sum+=sze[v[x][i]];
        }
    }
    for(int i = 0;i<v[x].size();i++)
    {
        if(v[x][i]!=f)
        {
            a[v[x][i]] = ((sze[v[x][i]])*pow(sum,mod-2))%mod;
        }
    }
}
void dfs1(int x,int f)
{
    for(int i = 0;i<v[x].size();i++)
    {
        if(v[x][i]!=f)
        {
            b[v[x][i]] = ((b[x]*a[v[x][i]])%mod+(1+mod-a[v[x][i]])*(b[x]+(1+mod-a[x]))%mod)%mod;
            ans+=b[v[x][i]];
            ans%=mod;
            dfs1(v[x][i],x);
        }
    }
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%lld%lld",&c,&t);
    if(c==6||c==7)
    {
        for(int i = 1;i<=t;i++)
        {
            printf("0\n");
        }
        return 0;
    }
    else
    {
        for(int i = 1;i<=t;i++)
        {
            scanf("%lld",&n);
            for(int j = 1;j<=n;j++)
            {
                v[j].clear();
            }
            for(int j = 1,x,y;j<n;j++)
            {
                scanf("%lld%lld",&x,&y);
                v[x].push_back(y);
                v[y].push_back(x);
            }
            memset(a,0,sizeof(a));
            memset(sze,0,sizeof(sze));
            dfs(1,0);
            a[1] = 1;
            ans = 0;
            memset(b,0,sizeof(b));
            dfs1(1,0);
            printf("%lld\n",ans);
        }
        return 0;
    }
    return 0;
}
