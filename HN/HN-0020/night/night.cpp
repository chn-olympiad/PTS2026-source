#include <bits/stdc++.h>
#define ll long long
#define pll pair<ll,ll>
#define fs first
#define sc second
#define all(v) v.begin(),v.end()
#define pb push_back
#define pf push_front
#define ppb pop_back
#define ppf pop_front
using namespace std;
void MAX(ll &x,ll y){x=x>y?x:y;}
void MIN(ll &x,ll y){x=x<y?x:y;}
const ll N=255;
ll n,m,a[N],b[N],s[N],a1[N<<2];
void solve()
{
    cin>>n>>m,s[n+1]=0;
    for(ll i=1;i<=n;i++)
        cin>>a[i],s[i]=s[i-1]^a[i];
    for(ll i=1;i<=m;i++)
        cin>>b[i];
    if(m==1)
    {
        if(s[n]==b[1])
        {
            cout<<"Yes\n";
            for(ll i=1;i<=n-m;i++)
                cout<<"1 ";
            cout<<'\n';
        }
        else cout<<"No\n";
        return;
    }
    ll sum=s[n];
    for(ll i=1;i<=m;i++)
        sum^=b[i];
    if(sum)
        return void(cout<<"No\n");
    for(ll S=0;S<(1ll<<n-m);S++)
    {
        for(ll i=1;i<=n;i++)
            a1[i+n]=a[i];
        ll l=n+1,r=n*2;
        for(ll i=0;i<n-m;i++)
        {
            if(S>>i&1)
                a1[++r]=a1[l]^a1[l+1],l+=2;
            else a1[--l]=a1[r]^a1[r-1],r-=2;
        }
        bool ck=1;
        for(ll i=l;i<=r&&ck;i++)
            ck&=a1[i]==b[i-l+1];
        if(ck)
        {
            cout<<"Yes\n";
            for(ll i=0;i<n-m;i++)
                cout<<2-(S>>i&1)<<' ';
            cout<<'\n';
            return;
        }
    }
    cout<<"No\n";
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    ll C,T;cin>>C>>T;
    while(T--) solve();
    return 0;
}