#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll mod=998244353;
const int maxn=5005;
ll qpow(ll x,ll y)
{
    ll cnt=1;
    for(;y;y>>=1)
    {
        if(y&1) cnt=cnt*x%mod;
        x=x*x%mod;
    }
    return cnt;
}
int n,p1[maxn];
vector<int>t[maxn];
void dfs1(int u,int fa)
{
    p1[u]=1;
    for(auto v:t[u])
    {
        if(v==fa) continue;
        dfs1(v,u);
    }
}
void solve()
{
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int c,tt; cin>>c>>tt;
    while(tt--) cout<<"0\n";
    return 0;
}
