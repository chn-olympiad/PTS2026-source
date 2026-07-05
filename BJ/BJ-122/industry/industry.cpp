#include <bits/stdc++.h>

using namespace std;
const int MAXN = 100002;

int c,n,m;
int dep[MAXN];
int fa[MAXN][22];
vector <int> links[MAXN];

void Dfs(int u,int father)
{
    fa[u][0] = father;
    dep[u] = dep[father] + 1;

    auto &link = links[u];
    for(auto v : link)
    {
        if(v == father)
            continue;
        Dfs(v,u);
    }
}

void CreateST()
{
    for(int i = 1;i <= 20;i++)
        for(int j = 1;j <= n;j++)
            fa[j][i] = fa[fa[j][i - 1]][i - 1];
}

int LCA(int x,int y)
{
    if(dep[x] < dep[y]) swap(x,y);
    for(int i = 20;i >= 0;i--)
        if(dep[fa[x][i]] >= dep[y])
            x = fa[x][i];
    if(x == y)
        return x;
    for(int i = 20;i >= 0;i--)
    {
        if(fa[x][i] != fa[y][i])
        {
            x = fa[x][i];
            y = fa[y][i];
        }
    }

    return fa[x][0];
}

vector <int> vec[MAXN];
bool Cmp(int x,int y) { return x > y; }

int X;
int Get(int s,int t,int r)
{
    if(s == X)
    {
        if(s == t)
        {
            if(1 <= r) return 1;
            else return 0;
        }
        else
        {
            if(2 <= r) return 1;
            else return 0;
        }
    }
    else
    {
        if(s == t)
        {
            if(1 <= r) return 1;
            else return 0;
        }
        else if(X == t)
        {
            if(2 <= r) return 1;
            else return 0;
        }
        else
        {
            if(3 <= r) return 1;
            else return 0;
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    cin >> c >> n;
    for(int i = 1;i < n;i++)
    {
        int u,v;
        cin >> u >> v;
        links[u].push_back(v);
        links[v].push_back(u);
    }

    cin >> m;
    if(c == 1)
    {
        for(int i = 1;i <= n;i++)
        {
            if(links[i].size() == n - 1)
            {
                X = i;
                break;
            }
        }

        while(m--)
        {
            int s,t,ox,oy,r;
            cin >> s >> t >> ox >> oy >> r;
            vector <int> vec; vec.clear();
            if(s == t && s != X) vec.push_back(s);
            else
            {
                vec.push_back(X);
                if(s != X) vec.push_back(s);
                if(t != X) vec.push_back(t);
            }
            if(ox == 0 && oy == 0)
                cout << Get(s,t,r) << '\n';
            else if(ox == 0 && oy == 1)
            {
                int res = 0;
                for(auto tt : vec)
                    res += Get(s,tt,r);
                cout << res << '\n';
            }
            else if(ox == 1 && oy == 0)
            {
                int res = 0;
                for(auto ss : vec)
                    res += Get(ss,t,r);
                cout << res << '\n';
            }
            else
            {
                int res = 0;
                for(auto ss : vec)
                    for(auto tt : vec)
                        res += Get(ss,tt,r);
                cout << res << '\n';
            }
        }

        return 0;
    }

    while(m--)
    {
        int root,x,o,r;
        cin >> root >> x >> o >> o >> r;
        Dfs(root,0);
        CreateST();
        for(int i = 1;i <= n;i++) vec[i].clear();
        for(int i = 1;i <= n;i++)
        {
            for(int j = 1;j < i;j++)
            {
                int lca = LCA(i,j);
                if(lca != i && lca != j)
                    continue;
                if(lca == i)
                    vec[i].push_back(j);
                else
                    vec[j].push_back(i);
            }
        }

        for(int i = 1;i <= n;i++)
            if(!vec[i].empty())
                sort(vec[i].begin(),vec[i].end(),Cmp);
        // for(int i = 1;i <= n;i++)
        // {
        //     cout << vec[i].size() << ": ";
        //     for(auto v : vec[i])
        //         cout << v << " ";
        //     cout << endl;
        // }
        
        int cnt = 0;
        for(int i = 1;i <= n;i++)
        {
            if(i == x)
                continue;
            auto &curx = vec[x];
            auto &curi = vec[i];
            bool bb = false;
            for(int j = 0;j < min(curx.size(),curi.size());j++)
            {
                if(curx[j] == curi[j])
                    continue;
                if(curx[j] > curi[j])
                {
                    bb = true;
                    break;
                }
            }

            if(!bb && curx.size() >= curi.size()) bb = true;
            if(!bb) cnt++;
        }

        if(cnt + 1 <= r)
            cout << 1 << '\n';
        else
            cout << 0 << '\n';
    }

    return 0;
}