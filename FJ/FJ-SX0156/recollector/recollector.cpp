#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 998244353;
int ksm(int x,int y)
{
    int res = 1;
    while(y)
    {
        if(y&1) res = res*x%mod;
        x = x*x%mod;
        y >>= 1;
    }
    return res;
}
int p[5005],d[5005],ans[5005];
int c,T,n;
vector<int> b[5005];
void dfs(int k,int fa)
{
    if(b[k].size() == 1 && k != 1)
    {
        d[k] = 1;
        return;
    }
    int sum = 0;
    for(auto i:b[k])
    {
        if(i == fa) continue;
        dfs(i,k);
        sum = (sum+d[i])%mod;
    }
    for(auto i:b[k]) p[i] = d[i]*ksm(sum,mod-2)%mod;
    for(auto i:b[k]) d[k] = (d[i]+p[i]*(d[i]+1)%mod)%mod; 
}
void dfs2(int k,int fa)
{
    for(auto i:b[k])
    {
        if(i == fa) continue;
        ans[i] = (ans[k]*p[i]%mod+(ans[k]+1)*(1-p[i]+mod)%mod)%mod;
        dfs2(i,k);
    }
}
void solve()
{
    for(int i = 1;i <= n;i++)
    {
        b[i].clear();
        p[i] = d[i] = ans[i] = 0;
    }
    cin >> n;
    for(int i = 1,u,v;i <= n-1;i++)
    {
        cin >> u >> v;
        b[u].push_back(v);
        b[v].push_back(u);
    }
    dfs(1,-1);
    dfs2(1,-1);
    int Ans = 0;
    for(int i = 1;i <= n;i++) Ans = (Ans+ans[i])%mod;
    cout << Ans << "\n";
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> c >> T;
    while(T--) solve();
    return 0;
}