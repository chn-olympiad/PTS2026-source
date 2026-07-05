#include<iostream>
#include<vector>
using namespace std;
#define int long long
const int N = 1e5 + 5;
const int L = 21;

int n,m,pos,u[N],v[N],dep[N],f[N][L];
vector<int> g[N];

int calc(int x,int y,int r)
{
    if(r >= 3) return 1;
    if(r == 2)
    {
        if(x == y) return 1;
        if(x == pos || y == pos) return 1;
        else return 0;
    }
    if(x == y) return 1;
    return 0;
}

void init(int x,int fa)
{
    dep[x] = dep[fa] + 1; f[x][0] = fa;
    for(int i=1;(1<<i)<=dep[x];i++) f[x][i] = f[f[x][i-1]][i-1];
    for(auto v : g[x]) if(v != fa) init(v,x);
}

int lca(int x,int y)
{
    if(dep[x] < dep[y]) swap(x,y);
    for(int i=L-1;i>=0;i--)
        if(dep[x] - dep[y] >= (1 << i))
            x = f[x][i];
    if(x == y) return x;
    for(int i=L-1;i>=0;i--)
        if(f[x][i] != f[y][i])
            x = f[x][i], y = f[y][i];
    return f[x][0];
}

signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int ccc; cin >> ccc;
    cin >> n;
    for(int i=1;i<n;i++)
    {
        cin >> u[i] >> v[i];
        g[u[i]].push_back(v[i]); g[v[i]].push_back(u[i]);
    }
    if(ccc == 1)
    {
        pos = 1;
        for(int i=1;i<=n;i++) if(g[i].size() == n - 1) {pos = i; break;}
        cin >> m;
        while(m--)
        {
            int s,t,ox,oy,r; cin >> s >> t >> ox >> oy >> r;
            if(ox == 0 && oy == 0) cout << calc(s,t,r) << '\n';
            if(ox == 0 && oy == 1)
            {
                if(s == t) cout << calc(s,t,r) << '\n';
                else if(s == pos) cout << calc(s,s,r) + calc(s,t,r) << '\n';
                else if(t == pos) cout << calc(s,s,r) + calc(s,t,r) << '\n';
                else cout << calc(s,s,r) + calc(s,pos,r) + calc(s,t,r) << '\n';
            }
            if(ox == 1 && oy == 0)
            {
                if(s == t) cout << calc(s,t,r) << '\n';
                else if(s == pos) cout << calc(s,t,r) + calc(t,t,r) << '\n';
                else if(t == pos) cout << calc(s,t,r) + calc(t,t,r) << '\n';
                else cout << calc(s,t,r) + calc(pos,t,r) + calc(t,t,r) << '\n';
            }
            if(ox == 1 && oy == 1)
            {
                if(s == t) cout << calc(s,t,r) << '\n';
                else if(s == pos) cout << calc(s,t,r) + calc(s,s,r) + calc(t,t,r) + calc(t,s,r) << '\n';
                else if(t == pos) cout << calc(s,t,r) + calc(s,s,r) + calc(t,t,r) + calc(t,s,r) << '\n';
                else cout << calc(s,s,r) + calc(s,pos,r) + calc(s,t,r) + calc(pos,s,r) + calc(pos,pos,r) + calc(pos,t,r) + calc(t,s,r) + calc(t,pos,r) + calc(t,t,r) << '\n';
            }
        }
    }
    if(ccc == 2)
    {
        init(1,0);
        cin >> m;
        while(m--)
        {
            int s,t,ox,oy,r; cin >> s >> t >> ox >> oy >> r;
            if(ox == 0 && oy == 0) cout << 0 << '\n';
            else if(ox == 0 || oy == 0) cout << 1 << '\n';
            else {int l = lca(s,t); cout << dep[s] + dep[t] - dep[l] - dep[f[l][0]] << '\n';}
        }
    }
    return 0;
}
