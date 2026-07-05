#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5050, M = 1e6+24, mod = 998244353;
int n, q;
int d[N];
struct fs
{
    int a, b;
    fs operator + (const fs & w)const
    {
        return {a * w.b + b * w.a, b * w.b};
    }
    fs operator * (const fs & w)const
    {
        return {a * w.a, b * w.b};
    }
};
vector<int> g[N];
int ksm(int a, int b)
{
    int res = 1;
    while(b)
    {
        if(b % 2 == 1) res = (res * a) % mod;
        a = (a * a) % mod;
        b >>= 1;
    }
    return res;
}
int qm(int a, int b)
{
    return a * ksm(b, mod - 2) % mod;
}
//~ void dfs(int u, int fa, fs now)
//~ {
    //~ for(auto v : g[u])
    //~ {
        //~ if(v != fa)
        //~ {
            //~ dfs(v, u);
            
        //~ }
    //~ }
//~ }
// void dfs1(int u, int fa)
// {
//     for(auto v : g[u])
//     {
//         if(v != fa)
//         {
//             dfs1(v, u);
//         }
//     }
//     vector<int> ve;
//     for(int v : g[u])
//     {
//         if(v != fa)
//         {
//             ve.push_back(v);
//         }
//     }
//     int p=ve.size();
//     for(int i = 0; i < p; i++)
//     {
        
//     }
// }
int ans;
// void dfs2(int u, int fa)
// {
//     for(auto v : g[u])
//     {
//         if(v != fa)
//         {
//             dfs2(v, u);
//         }
//     }
// }
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
    int _, T;
    cin >> _ >> T;
    while(T--)
    {
        cin >> n;
        if(n <= 20)
        {

        }
        bool flg = 1;
        for(int i = 1; i < n; i++)
        {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
            if(u != i || v != (i + 1)) flg = 0;
        }
        if(flg)
        {
            cout << "0\n";
            continue;
        }
        // dfs1(1, 0);
        // dfs2(1, 0);
        cout << ans << "\n";
        for(int i = 1; i <= n; i++)
        {
            g[i].clear();
        }
    }
	return 0;
}
