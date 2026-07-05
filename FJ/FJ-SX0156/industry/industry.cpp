#include<bits/stdc++.h>
using namespace std;
int c,T,n,dep[100005],fa[100005][25];
vector<int> b[100005];
void dfs(int k,int f)
{
    fa[k][0] = f;
    for(int j = 1;j <= 20;j++)
    {
        fa[k][j] = fa[fa[k][j-1]][j-1];
    }
    for(auto i:b[k])
    {
        if(i == f) continue;
        dep[i] = dep[k]+1;
        dfs(i,k);
    }
}
int lca(int x,int y)
{
    if(dep[x] < dep[y]) swap(x,y);
    while(dep[x] != dep[y])
    {
        for(int i = 20;i >= 0;i--)
        {
            if(dep[fa[x][i]] >= dep[y]) x = fa[x][i];
        }
    }
    if(x == y) return x;
    for(int i = 20;i >= 0;i--)
    {
        if(fa[x][i] != fa[y][i]) x = fa[x][i],y = fa[y][i];        
    }
    return fa[x][0];
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> c >> n;
    for(int i = 1,u,v;i <= n-1;i++)
    {
        cin >> u >> v;
        b[u].push_back(v);
        b[v].push_back(u);
    }
    dfs(1,0);
    if(c == 1)
    {
        int id;
        for(int i = 1;i <= n;i++)
        {
            if(b[i].size() == n-1) id = i;
        }
        cin >> T;
        while(T--)
        {
            int s,t,ox,oy,r;
            cin >> s >> t >> ox >> oy >> r;
            set<int> X,Y;
            if(ox == 0) X.insert(s);
            else X.insert(s),X.insert(id),X.insert(t);
            if(oy == 0) Y.insert(t);
            else Y.insert(s),Y.insert(id),Y.insert(t);
            int ans = 0;
            for(auto i:X)
            {
                for(auto j:Y) ans += ((i == id?(j == id?1:2):(j == i?1:(j == id?2:3))) <= r);
            }
            cout << ans << "\n";
        }
    }
    if(c == 0)
    {
        cin >> T;
        while(T--)
        {
            int s,t,ox,oy,r;
            cin >> s >> t >> ox >> oy >> r;
            if(ox == 0) cout << ((s == t || oy)?1:0) << "\n";
            else cout << (oy?dep[s]+dep[t]-2*dep[lca(s,t)]+1:1) << "\n";
        }
    }
    return 0;
}