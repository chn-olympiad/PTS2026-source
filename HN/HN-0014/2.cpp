#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int f[1<<22],g[1<<22],h[1<<22];
signed main()
{
    freopen("1.in","r",stdin);
    freopen("2.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int n,m;
    cin>>n>>m;
    for(int i=0;i<=n;i++) cin>>f[i];
    for(int i=0;i<=m;i++) cin>>g[i];
    for(int i=0;i<=n;i++)
        for(int j=0;j<=m;j++)
            h[i+j]+=f[i]*g[j]%mod;
    for(int i=0;i<=n+m;i++) cout<<(h[i]%mod)<<' ';
    return 0;
}