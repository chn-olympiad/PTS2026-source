#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
using namespace std;
int a,b,T = 1,n,m,k,dp[2005][2005],siz[2005],ye[2005],cat[2005],root = 1;
int A,B,C,D,E;
string s,t;
vector<int>ve[200005];
int dm(int x)
{
    if(x == 0)return 1;
    return x;
}
void dfs(int x,int fa,int root)
{
    siz[x] = ye[x] = 0;
    int flag = 0;
    for(int i = 0;i < ve[x].size();i ++)
        if(ve[x][i] != fa)dfs(ve[x][i],x,root),flag = 1,siz[x] += siz[ve[x][i]] + ye[ve[x][i]],ye[x] += ye[ve[x][i]];
    if(!flag)ye[x] = 1;
    dp[root][x] = siz[x];
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin >> T;
    cin >> n;
    for(int i = 1,u,v;i < n;i ++)
    {
        cin >> u >> v;
        ve[u].push_back(v),ve[v].push_back(u);
    }
    for(int i = 1;i <= n;i ++)
    {
        dfs(i,0,i);
        for(int j = 1;j <= n;j ++)cat[j] = dp[i][j];
        sort(cat + 1,cat + n + 1,greater<int>());
        for(int j = 1;j <= n;j ++)
        {
            int l = 1,r = n;
            while(l < r)
            {
                int mid = (l + r) >> 1;
                if(cat[mid] <= dp[i][j])r = mid;
                else l = mid + 1;
            }
            dp[i][j] = l;
        }
    }
    cin >> m;
    for(int i = 1;i <= m;i ++)
    {
        cin >> A >> B >> C >> D >> E;
        //cout << dp[A][B] << " " << E << '\n';
        if(dp[A][B] > E)cout << "0\n";
        else cout << "1\n";
    }
}
/*
ran jin le
*/
