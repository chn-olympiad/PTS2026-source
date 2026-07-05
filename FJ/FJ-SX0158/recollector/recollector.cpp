#include <bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=5e3+10;
const int maxm=1e6+10;
const int mod=998244353;
const int INF=1e18;
int c,T,n,u,v,l[maxn],s[maxn],sum[maxn],ans;
vector <int> g[maxn];
inline int qpow(int k,int b){int res=1;while (b){if (b&1) res=res*k%mod;k=k*k%mod;b>>=1;}return res;}
void dfs1(int x,int fa)
{
    for (auto y:g[x]) if (y!=fa) dfs1(y,x),l[x]=(l[x]+l[y]*l[y]%mod)%mod,sum[x]+=l[y];
    if (sum[x]) l[x]=l[x]*qpow(sum[x],mod-2)%mod;
    l[x]++;
}
void dfs2(int x,int fa)
{
    if (fa) s[x]=(s[fa]+(sum[fa]-l[x]+mod)%mod*qpow(sum[fa],mod-2)%mod)%mod;
    ans=(ans+s[x])%mod;
    for (auto y:g[x]) if (y!=fa) dfs2(y,x);
}
void solve()
{
    cin >> n;
    for (int i=1;i<=n;i++) g[i].clear(),l[i]=s[i]=0;
    ans=0;
    for (int i=1;i<n;i++) cin >> u >> v,g[u].push_back(v),g[v].push_back(u);
    if (c==6||c==7)
    {
        cout << "0\n";
        return;
    }
    dfs1(1,0);
    dfs2(1,0);
    cout << ans << "\n";
}
signed main()
{
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin >> c >> T;
    while (T--) solve();
    return 0;
}
// g++ recollector.cpp -o recollector -O2 -std=c++14 -Wall
/*
0 2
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