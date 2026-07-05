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
const ll N=3e3+5,inf=1e18;
ll n,m;
string s;
bool check(string t)
{
    if(t.size()<s.size()) return 0;
    for(ll i=0;i<t.size()-s.size()+1;i++)
        if(t.substr(i,s.size())==s)
            return 1;
    return 0;
}
ll calc(string t)
{
    ll ret=0;
    for(ll l=0;l<t.size();l++)
    {
        bool op=0;
        for(ll r=l;r<t.size();r++)
        {
            if(r-l+1>s.size()||t[r]>s[r-l])
                break;
            else if(t[r]<s[r-l])
                {ret+=t.size()-r;break;}
            else ret+=r-l+1<s.size();
        }
    }
    return ret;
}
ll W(ll x){return x<n?x*(x+1)/2:(n-1)*(x+1)-n*(n-1)/2;}
ll f[N],g[N];
void solve0()
{
    if(W(n)>m)
        return void(cout<<"Impossible\n");
    if(n==1)
        return void(cout<<(!m?"0\n":"Impossible\n"));
    for(ll i=1;i<=m;i++)
        f[i]=inf;
    f[0]=0;
    for(ll i=n;W(i)<=m;i++)
    {
        ll x=W(i);
        if(i<f[x]) f[x]=i,g[x]=i;
    }
    for(ll i=1;i<=m;i++)
    {
        for(ll j=1;W(j)<=i;j++)
        {
            ll x=i-W(j);
            if(f[x]+j+1<f[i])
                f[i]=f[x]+j+1,g[i]=j;
        }
    }
    string t;
    for(ll i=m;;i-=W(g[i]))
    {
        for(ll j=0;j<g[i];j++)
            t+='0';
        if(i^W(g[i])) t+='1';
        else break;
    }
    reverse(all(t));
    cout<<t<<'\n';
}
void solve()
{
    cin>>n>>m>>s;bool ck=1;
    for(auto i:s) ck&=i=='0';
    if(ck) return solve0();
    queue<string> q;q.push("");
    while(q.size())
    {
        auto t=q.front();q.pop();
        ll w=calc(t);
        if(w==m&&check(t))
            return void(cout<<t<<'\n');
        if(w>=m) continue;
        if(t.size()<15)
            q.push(t+'0'),q.push(t+'1');
    }
    cout<<"Impossible\n";
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    ll C,T;cin>>C>>T;
    while(T--) solve();
    return 0;
}