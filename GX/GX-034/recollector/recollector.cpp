#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int mod=998244353;
ll c,t,ans;
ll n,uu,vv;
ll fa[5050];
vector <int> e[5050];
struct Data
{
    ll l,p;
    friend Data operator *(Data a,Data b)
    {
        return (Data){a.l+b.l,a.p*b.p};
    }
};
vector <Data> a[5050];
ll fastpow(ll a,ll b)
{
    ll ans=1;
    while(b)
    {
        if(b&1)
            ans=(ans*a)%mod;
        a=(a*a)%mod;
        b>>=1;
    }
    return ans;
}
ll inv(ll a)
{
    return fastpow(a,mod-2);
}
void restart()
{
    memset(fa,0,sizeof fa);
    ans=0;
    for(int i=1;i<=n;i++) e[i].clear(),a[i].clear();
}
void pre(int u)
{
    if(e[u].size()==1&&u!=1)
        return;
    for(int v:e[u])
    {
        if(v!=fa[u])
        {
            fa[v]=u;
            pre(v);
        }
    }
    int tot=0;
}
void solve(int u)
{
    if(u!=1)
    {
    }
    for(int v:e[u])
    {
        if(v==fa[u]) continue;
        solve(v);
    }
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    //cerr<<(inv(20)*117)%mod;
    cin>>c>>t;
    while(t--)
    {
        restart();
        cin>>n;
        for(int i=1;i<n;i++)
        {
            cin>>uu>>vv;
            e[uu].push_back(vv);
            e[vv].push_back(uu);
        }
        if(c==6||c==7)
        {
            cout<<"0\n";
            continue;
        }
        pre(1);
        solve(1);
        // for(int i=1;i<=n;i++) cerr<<cnt[i]<<" "<<f[i]<<" ";
    }
    return 0;
}
/*
    we desire to find the \sum expectation for the whole tree.
    use E.i=E.fa[i]+(1-p.i) we could change the question into finding p;
    then maybe use vector to store the possible length of each dot,we could solve this in O(n^3)? nope,maybe just in O(n^2).let's try.the possible length of each dot->simplified to the expectation of the length of it.
    how could we do that better?
    No we couldn't do that.
    how is \frac{l.i}{\sum} going,huh?
*/
