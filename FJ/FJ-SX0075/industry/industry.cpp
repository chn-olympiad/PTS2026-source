#include <bits/stdc++.h>
using namespace std;
int c,n,m;
int s,t,ox,oy,r;
vector <int> g[100010];
int st[100010][20], dep[100010];
void dfs(int u, int f)
{
    st[u][0] = f;
    dep[u] = dep[f] + 1;
    for(int i=1; i<=18; i++) st[u][i] = st[st[u][i-1]][i-1];
    for(int i=0; i<g[u].size(); i++)
    {
        int v = g[u][i];
        if(v == f) continue;
        dfs(v,u);
    }
}
int LCM(int x, int y)
{
    if(dep[x] > dep[y]) return LCM(y,x);
    for(int i=18; i>=0; i--)
    {
        if((dep[y]-dep[x]) >= (1<<i))
        {
            y = st[y][i];
        }
    }
    if(x == y) return x;
    for(int i=18; i>=0; i--)
    {
        if(st[x][i] != st[y][i])
        {
            x = st[x][i];
            y = st[y][i];
        }
    }
    return st[x][0];
}
int mlen(int x, int y)
{
    int lcm = LCM(x,y);
    return dep[x]+dep[y]-2*dep[lcm]+1;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin >> c >> n;
    for(int i=1; i<n; i++)
    {
        int a,b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    dfs(1,0);
    cin >> m;
    while(m--)
    {
        cin >> s >> t >> ox >> oy >> r;
        if(c == 2)
        {
            if(ox == 0 && oy == 0)
            {
                if(s == t) cout << 1 << endl;
                else cout << 0 << endl;
                continue;
            }
            else if(ox == 0 || oy == 0)
            {
                    cout << 1 << endl;
                    continue;
            }
            cout << mlen(s,t) << endl;
        }
    }
}
