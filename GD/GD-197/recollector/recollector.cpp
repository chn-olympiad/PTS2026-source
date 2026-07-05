#include <algorithm>
#include <fstream>
#include <bitset>
#include <string>
#include <vector>
#include <array>

#define fori(i,a,b) for(int i=(a);i<=(b);i++)
#define fori0(i,a,b) for(int i=(a);i<(b);i++)
#define ford(i,a,b) for(int i=(a);i>=(b);i--)
#define rgall(a) (a).begin(),(a).end()
#define rgany(a,l,r) (a).begin()+(l),(a).begin()+(r)
#define rgo1(a,n) rgany(a,1,((n)+1))
#define rgcnt(a,n) rgany(a,0,(n))

using namespace std;

ifstream cin("recollector.in");
ofstream cout("recollector.out");

typedef vector<long long> vll;

array<vector<int>,5001>         T;
array<long long,5001>           invs;
array<int,5001>                 sz,dep;
array<vll,5001>                 anss,dp;
constexpr int                   p=119<<23|1;
int                             n;

long long powi(long long a,long long b=p-2,long long m=p)
{
    long long c=1;
    while(b)
    {
        if(b&1)
            c=b*c%p;
        a=a*a%p;
        b>>=1;
    }
    return c;
}

vll operator*(vll a,vll b)
{
    vll c(a.size()+b.size()-1);
    fori0(i,0,a.size())
        fori0(j,0,b.size())
            c[i+j]+=a[i]*b[j]%p;
    for(auto& i:c)
        i%=p;
    return c;
}
void DFS(int u,int fa)
{
    // cout<<u<<'?'<<endl;
    sz[u]=1,dep[u]=1;
    if(fa)
        T[u].erase(find(rgall(T[u]),fa));
    if(T[u].empty())
    {
        dp[u]={0,1};
        return;
    }
    vector<vll> dp0,dp1;
    dp0.push_back({1});
    for(int i:T[u])
        DFS(i,u),sz[u]+=sz[i],dep[u]=max(dep[u],dep[i]+1),dp0.push_back(dp[i]);
    dp[u].resize(dep[u]+1);
    dp0.push_back({1}),dp1=dp0;
    int m=T[u].size();
    fori(i,1,m)
        dp0[i]=dp0[i]*dp0[i-1];
    // cout<<m<<'!'<<endl;
    ford(i,m,1)
        dp1[i]=dp1[i]*dp1[i+1];
    // cout<<m<<'!'<<endl;
    fori(i,1,m)
    {
        long long a=0;
        auto dp2=dp0[i-1]*dp1[i+1];
        int v=T[u][i-1];
        fori0(j,1,dp[v].size())
            fori0(k,0,dp2.size())
            {
                long long b=dp[v][j]*dp2[k]%p*j%p*invs[j+k]%p;
                a+=b,dp[u][j+1]+=b;
            }
        anss[u].push_back(a%p);
        for(auto& i:dp[u])
            i%=p;
    }
    // cout<<u<<'?'<<endl;
}
void DFS_ans(int u,int fa,long long& ans)
{
    fori0(i,0,T[u].size())
    {
        DFS_ans(T[u][i],u,ans),ans+=(p+1-anss[u][i])*sz[T[u][i]]%p;
        // cout<<anss[u][i]*6%p<<' '<<u<<"->"<<T[u][i]<<endl;
    }
}

int main(int argc,char* argv[])
{
    ios::sync_with_stdio(false);
    invs[1]=1;
    fori(i,2,5000)
        invs[i]=(p-p/i)*invs[p%i]%p;
    int testcnt;
    cin>>testcnt>>testcnt;
    while(testcnt--)
    {
        cin>>n;
        fori(i,2,n)
        {
            int u,v;
            cin>>u>>v;
            T[u].push_back(v),T[v].push_back(u);
        }
        long long ans=0;
        DFS(1,0);
        DFS_ans(1,0,ans);
        cout<<ans%p<<'\n';
        fori(i,1,n)
            T[i].clear(),anss[i].clear(),dp[i].clear();
    }
    return 0;
}