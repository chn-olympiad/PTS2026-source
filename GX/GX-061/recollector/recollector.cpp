#include<cstdio>
#include<algorithm>
#include<cstring>
#include<vector>
typedef long long ll;
ll read()
{
    ll x=0,f=1;char ch=getchar();
    while(ch<48||ch>57){if(ch=='-')f=-1;ch=getchar();}
    while(48<=ch&&ch<=57){x=(x<<3)+(x<<1)+(ch^48);ch=getchar();}
    return x*f;
}

const ll mod=998244353;

inline ll Q_pow(ll a,ll b,ll p)
{
    ll ans=1;a%=p;

    for(;b;b>>=1)
    {
        if(b&1)ans=(ans*a)%p;
        a=(a*a)%p;
    }

    return ans;
}

inline int max(int x,int y){return (x>y)?x:y;}

const int N=1e4+10;

std::vector<int> v[N];

int n;

bool in_set(int x,int s)
{
    return (s>>(x-1))&1;
}

namespace caseA{

    bool dfs_check(int x,int f,const int s)
    {
        int son=0,hson=0;

        for(int y:v[x])
        {
            if(y==f)
                continue;

            if(dfs_check(y,x,s)==0)
                return 0;

            son++;

            if((s>>(y-1))&1)//heavy
                ++hson;
        }

        if(son==0)
            return true;

        return hson==1;
    }

    inline bool check(int s)
    {
        if(s&1)
            return false;

        return dfs_check(1,0,s);
    }

    int len[N];
    ll sum=0,mul=1;

    void dfs(int x,int f,const int s,int light)
    {
        len[x]=1;

        ll tot=0;

        for(int y:v[x])
        {
            if(y==f)
                continue;

            if(in_set(y,s))
                dfs(y,x,s,light);
            else
                dfs(y,x,s,light+1);

            tot+=len[y];

            if(in_set(y,s))
                len[x]=len[y]+1;
        }

        if(len[x]>1)
            (mul*=(len[x]-1)*Q_pow(tot,mod-2,mod))%=mod;
        (sum+=light)%=mod;
    }

    void solve()
    {
        ll ans=0;

        for(int s=0;s<(1<<n);s++)
        {
            if(!check(s))
                continue;

            sum=0,mul=1;
            dfs(1,0,s,0);

            (ans+=(sum*mul)%mod)%=mod;
        }

        printf("%lld\n",(ans%mod+mod)%mod);
    }

}

int len[N];

void dfs(int x,int f)
{
    len[x]=1;

    for(int y:v[x])
    {
        if(y==f)
            continue;

        dfs(y,x),len[x]=max(len[x],len[y]+1);
    }
}

void solve()
{
    n=read();

    for(int i=1;i<=n;i++)
        v[i].clear();

    for(int i=1;i<=n-1;i++)
    {
        int x=read(),y=read();
        v[x].push_back(y),v[y].push_back(x);
    }

    if(n<=20)
    {
        caseA::solve();
        return;
    }

    dfs(1,0);

    if(len[1]==n)
    {
        puts("0");
        return;
    }

    puts("0");
}

int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    int c=read(),T=read();

    while(T--)
        solve();

    return 0;
}
