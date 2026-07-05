#include<bits/stdc++.h>
#define pr pair
#define f first
#define s second
#define ll unsigned long long
#define mp make_pair
#define pii pr<int,int>
#define piii pr<int,pii>
using namespace std;
const ll m=998244353;
ll pw(ll a,ll b=m-2)
{
    ll r=1;
    while(b)
    {
        if(b&1) r=r*a%m;
        a=a*a%m;
        b>>=1;
    }
    return r;
}
ll ri[5003];
vector<int> e[5003];
ll dp[5003][5003];
int sz[5003];
ll nx[5003];
ll tp[5003];
ll av[5003];
ll ans;
void dfs(int x,int p=-1)
{
    sz[x]=1;
    dp[x][1]=1;
    if(p!=-1&&e[x].size()==1) return;
    for(int t:e[x]) if(t!=p)
    {
        dfs(t,x);
        int cn=sz[x]+sz[t];
        for(int i=1;i<=cn;i++) nx[i]=0;
        for(int i=1;i<=sz[x];i++) for(int j=1;j<=sz[t];j++) nx[i+j]+=dp[x][i]*dp[t][j]%m;
        sz[x]=cn;
        for(int i=1;i<=cn;i++) dp[x][i]=nx[i]%m;
    }
    for(int i=1;i<=sz[x];i++) av[i]=0;
    for(int t:e[x]) if(t!=p)
    {
        for(int i=1;i<=sz[x];i++) tp[i]=dp[x][i];
        int ff=1;
        ll iv;
        while(dp[t][ff]==0) ff++;
        iv=pw(dp[t][ff]);
        int en=sz[x]-sz[t];
        for(int i=1;i<=en;i++)
        {
            ll g=iv*tp[i+ff]%m;
            for(int j=1;j<=sz[t];j++)
            {
                ll fp=g*dp[t][j]%m;
                ll ps=fp*j%m*ri[i+j-1]%m;
//                cout<<"O "<<ps<<' '<<(en-1)<<endl;
                ans+=ps*(en-1)%m;
                av[j+1]+=ps;
                tp[i+j]=(tp[i+j]+m-fp)%m;
            }
        }
    }
    for(int i=1;i<=sz[x];i++) dp[x][i]=av[i]%m;
//    for(int i=1;i<=sz[x];i++) cout<<dp[x][i]<<' ';
//    cout<<endl;
}
void sl()
{
    ans=0;
    int n;
    cin>>n;
    if(n==1)
    {
        cout<<"0\n";
        return;
    }
    for(int i=0;i<n;i++) e[i].clear();
    int u,v;
    for(int i=1;i<n;i++)
    {
        cin>>u>>v;
        u--;
        v--;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(0);
    cout<<ans%m<<endl;
}
int main()
{
    for(int i=1;i<=5000;i++) ri[i]=pw(i);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios_base::sync_with_stdio(0);
    int c,t;
    cin>>c>>t;
    while(t--) sl();
    return 0;
}/*0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
