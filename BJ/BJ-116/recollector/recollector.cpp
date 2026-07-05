#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll mod=998244353;
const ll N=5005;
ll n;
vector<ll> a[N];
ll ksm(ll x,ll y=mod-2)
{
    ll s=1;
    while(y)
    {
        if(y&1)
        {
            s*=x;
            s%=mod;
        }
        x*=x;
        x%=mod;
        y>>=1;
    }
    return s;
}
ll dp[N][N],v[N],lk[N];
ll tot[N][N];
void get(ll i,ll c,ll fa,ll now=0,ll lu=1)
{
    // cout<<"?"<<c<<"#"<<i<<":"<<a[c][i]<<" "<<a[c].size()<<" "<<now<<" "<<lu<<"\n";
    if(i==a[c].size())
    {
        for(ll j=0;j<i;j++)
        {
            if(a[c][j]==fa) continue;
            // cout<<c<<":"<<v[j]+1<<" "<<v[j]*ksm(now)%mod*lu%mod<<"\n";
            if(dp[c][v[j]+1]==0)
            {
                tot[c][++tot[c][0]]=v[j]+1;
            }
            dp[c][v[j]+1]+=v[j]*ksm(now)%mod*lu%mod;
            dp[c][v[j]+1]%=mod;
            lk[a[c][j]]+=(1-(v[j]*ksm(now)%mod)+mod)%mod*lu%mod;
            lk[a[c][j]]%=mod;
        }
        return ;
    }
    if(a[c][i]==fa) return get(i+1,c,fa,now,lu);
    for(ll k=1;k<=tot[a[c][i]][0];k++)
    {
        ll j=tot[a[c][i]][k];
        if(dp[a[c][i]][j]!=0)
        v[i]=j,get(i+1,c,fa,now+j,lu*dp[a[c][i]][j]%mod);
    }
}
void dfs(ll c,ll fa=0)
{
    ll i;
    for(i=0;i<a[c].size();i++)
    {
        if(a[c][i]==fa) continue;
        dfs(a[c][i],c);
    }
    if(a[c].size()==1&&fa!=0)
    {
        dp[c][1]=1;
        tot[c][0]=1;
        tot[c][1]=1;
        return ;
    }
    get(0,c,fa);
}
ll ans[N];
void up(ll c,ll fa=0,ll now=0)
{
    now%=mod;
    ans[c]=now;
    for(ll i=0;i<a[c].size();i++)
    {
        if(a[c][i]==fa)
        {
            continue;
        }
        up(a[c][i],c,now+lk[a[c][i]]);
    }
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    ll i,j,m,l,r,o,s=0,k,x,y,c,t;
    cin>>c>>t;
    while(t--)
    {
        cin>>n;
        for(i=1;i<=n;i++)
        {
            v[i]=lk[i]=ans[i]=0;
            for(j=0;j<=n;j++)
            {
                dp[i][j]=tot[i][j]=0;
            }
        }
        s=0;
        for(i=1;i<=n;i++) a[i].clear();
        for(i=1;i<n;i++)
        {
            cin>>x>>y;
            a[x].push_back(y);
            a[y].push_back(x);
        }
        dfs(1);
        up(1);
        for(i=1;i<=n;i++)
        {
            s+=ans[i];
            // cout<<lk[i]<<" "<<ans[i]<<"\n";
            s%=mod;
        }
        cout<<s<<"\n";
    }
    return 0;
}