#include <bits/stdc++.h>
#define ll long long
#define pll pair<ll,ll>
#define fs first
#define sc second
#define all(v) v.begin(),v.end()
#define pb push_back
#define ppb pop_back
using namespace std;
void MAX(ll &x,ll y){x=x>y?x:y;}
void MIN(ll &x,ll y){x=x<y?x:y;}
namespace force
{
    const ll N=15;
    ll n;
    vector<ll> e[N],e1[N];
    ll cmp(ll x,ll y)
    {
        ll sz1=e[x].size(),sz2=e[y].size();
        for(ll i=0;i<min(sz1,sz2);i++)
        {
            ll w=cmp(e[x][i],e[y][i]);
            if(w==1) return 1;
            if(w==-1) return -1;
        }
        if(sz1==sz2) return 0;
        return sz1>sz2?1:-1;
    }
    void dfs(ll x,ll F)
    {
        e[x].clear();
        for(auto y:e1[x]) if(y^F) e[x].pb(y),dfs(y,x);
        sort(all(e[x]),[&](ll x,ll y){return cmp(x,y)==1;});
    }
    void solve()
    {
        cin>>n;
        for(ll i=1,x,y;i<n;i++)
            cin>>x>>y,e1[x].pb(y),e1[y].pb(x);
        ll m;cin>>m;
        while(m--)
        {
            ll s,t,ox,oy,lim,rk=1;
            cin>>s>>t>>ox>>oy>>lim;
            dfs(s,0);
            for(ll i=1;i<=n;i++)
                rk+=cmp(i,t)==1;
            cout<<(rk<=lim)<<'\n';
        }
    }
}
namespace solve1
{
    const ll N=1e5+5;
    ll n,rt,d[N];
    vector<ll> get(ll s,ll t)
    {
        if(s==t) return {s};
        if(s==rt||t==rt) return {s,t};
        return {s,rt,t};
    }
    ll f(ll x,ll y)
    {
        if(x==y) return 1;
        if(x==rt) return 2;
        return y==rt?2:3;
    }
    void solve()
    {
        cin>>n;
        for(ll i=1,x,y;i<n;i++)
            cin>>x>>y,d[x]++,d[y]++;
        for(ll i=1;i<=n;i++)
            if(d[i]==n-1) rt=i;
        ll m;cin>>m;
        while(m--)
        {
            ll s,t,ox,oy,lim,ans=0;
            cin>>s>>t>>ox>>oy>>lim;
            auto S=!ox?vector<ll>{s}:get(s,t);
            auto T=!oy?vector<ll>{t}:get(s,t);
            for(auto i:S)
                for(auto j:T)
                    ans+=f(i,j)<=lim;
            cout<<ans<<'\n';
        }
    }
}
namespace solve2
{
    const ll N=1e5+5;
    ll n,ts,d[N],lg[N],dfn[N],st[25][N];
    vector<ll> e[N];
    void add(ll x,ll y){e[x].pb(y);}
    void dfs(ll x,ll F)
    {
        st[0][dfn[x]=++ts]=F;
        for(auto y:e[x])
            if(y^F) d[y]=d[x]+1,dfs(y,x);
    }
    ll get(ll x,ll y){return dfn[x]<dfn[y]?x:y;}
    ll LCA(ll x,ll y)
    {
        if(x==y) return x;
        x=dfn[x],y=dfn[y];
        if(x>y) swap(x,y);x++;
        ll k=lg[y-x+1];
        return get(st[k][x],st[k][y-(1ll<<k)+1]);
    }
    void solve()
    {
        cin>>n;
        for(ll i=2,x,y;i<=n;i++)
        {
            cin>>x>>y,add(x,y),add(y,x);
            lg[i]=lg[i>>1]+1;
        }
        dfs(1,0);
        for(ll i=1;i<=lg[n];i++)
            for(ll j=1;j<=n-(1ll<<i)+1;j++)
                st[i][j]=get(st[i-1][j],st[i-1][j+(1ll<<i-1)]);
        ll m;cin>>m;
        while(m--)
        {
            ll s,t,ox,oy,lim;
            cin>>s>>t>>ox>>oy>>lim;
            if(!ox&&!oy)
                cout<<(s==t)<<'\n';
            else if(ox&&oy)
                cout<<d[s]+d[t]-2*d[LCA(s,t)]+1<<'\n';
            else cout<<"1\n";
        }
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    ll C;cin>>C;
    if(C==5||C==6)
        return force::solve(),0;
    if(C==1) solve1::solve();
    if(C==2) solve2::solve();
    return 0;
}