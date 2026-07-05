#include<bits/stdc++.h>

using namespace std;

const int N = 4e5 + 5;
int n,q;
int tot,he[N];
int ne[N],ve[N];
void add(int u,int v)
{
    ve[++tot] = v;
    ne[tot] = he[u];
    he[u] = tot;
}

int cnt[N],sum[5];
vector<int> ve_x,ve_y;

void solve1()
{
    int x;
    cin >> n;
    for(int i = 1; i < n; i++)
    {
        int u,v; 
        cin >> u >> v;
        add(u,v); add(v,u);
        cnt[u]++; cnt[v]++;
    }
    for(int i = 1; i <= n; i++)
        if(cnt[i] == n - 1)
        {
            x = i;
            break;
        }
    //cout << x << "\n";
    cin >> q; //q = 1;
    while(q--)
    {
        int s,t,ox,oy,r;
        cin >> s >> t >> ox >> oy >> r;
        /*
        if(r > 3)
        {
            cout << "0\n";
            continue;
        }
        */
        sum[3] = sum[1] = sum[2] = 0;
        ve_x.clear(); ve_y.clear();
        if(ox == 0)
            ve_x.push_back(s);
        else
        {
            if(s == t) ve_x.push_back(s);
            else if(s != x && t != x)
            {
                ve_x.push_back(s);
                ve_x.push_back(x);
                ve_x.push_back(t);
            }
            else 
            {
                ve_x.push_back(s);
                ve_x.push_back(t);
                // if(t == x)
                // {
                //     ve_x.push_back(s),
                //     ve_x.push_back(x);
                // }
                // else
                // {
                //     ve_x.push_back(t),
                //     ve_x.push_back(x);
                // }
            }
        }
        if(oy == 0)
            ve_y.push_back(t);
        else
        {
            if(s == t) ve_y.push_back(s);
            else if(s != x && t != x)
            {
                ve_y.push_back(s);
                ve_y.push_back(x);
                ve_y.push_back(t);
            }
            else 
            {
                ve_y.push_back(s);
                ve_y.push_back(t);
                // if(s == x)
                //     ve_y.push_back(t),
                //     ve_y.push_back(x);
                // else
                //     ve_y.push_back(t),
                //     ve_y.push_back(x);
            }
        }

        //cout << ve_x.size() << " " << ve_y.size() << "\n";
        int ans = 0;
        for(auto i : ve_x)
            for(auto j : ve_y)
            {
                //cout << i << " " << j << "\n";
                if(i == j) sum[1]++;
                else if((i == x || (i != x && j == x))) sum[2]++;    
                else if((i != x && j != x)) sum[3]++;
            }
        for(int i = 1; i <= min(r,3); i++)
            ans += sum[i];
            //cout << ans << "\n";
        cout << ans << "\n";
    }
}

int fa[N],dep[N];
int sz[N],son[N];
int top[N];
void dfs1(int u)
{
    sz[u] = 1;
    for(int i = he[u]; i; i = ne[i])
    {
        int v = ve[i];
        if(v == fa[u]) continue;
        dep[v] = dep[u] + 1;
        fa[v] = u; dfs1(v);
        sz[u] += sz[v];
        if(sz[v] > sz[son[u]]) son[u] = v;
    }
}

void dfs2(int u,int Top)
{
    top[u] = Top;
    if(son[u]) dfs2(son[u],Top);
    for(int i = he[u]; i; i = ne[i])
    {
        int v = ve[i];
        if(v == fa[u] || v == son[u]) continue;
        dfs2(v,v);
    }
}
int LCA(int x,int y)
{
    while(top[x] ^ top[y])
    {
        if(dep[top[x]] < dep[top[y]]) swap(x,y);
        x = fa[top[x]];
    }
    if(dep[x] < dep[y]) return x;
    return y;
}
int dis(int x,int y)
{
    return dep[x] + dep[y] - 2 * dep[LCA(x,y)] + 1;
}

void solve2()
{
    cin >> n;
    for(int i = 1; i < n; i++)
    {
        int u,v; 
        cin >> u >> v;
        add(u,v); add(v,u);
    } dfs1(1); dfs2(1,1);
    cin >> q;
    while(q--)
    {
        int s,t,ox,oy,r;
        cin >> s >> t >> ox >> oy >> r;
        if(ox == 0)
        {
            if(oy == 0)
            {
                if(s == t) cout << "1\n";
                else cout << "0\n";
            }
            else
                cout << "1\n";
        }
        else
        {
            if(oy == 0) cout << "1\n";
            else cout << dis(s,t) << "\n";
        }
    }
}

vector<int> a;
//int k;
void dfs(int u,int fa)
{
    sz[u] = 1;
    for(int i = he[u]; i; i = ne[i])
    {
        int v = ve[i];
        if(v == fa) continue;
        dfs(v,u);
        sz[u] += sz[v];
    }

    a.push_back(sz[u]);
}

void solve3()
{
    //cout << "-1\n";
    cin >> n;
    for(int i = 1; i < n; i++)
    {
        int u,v; 
        cin >> u >> v;
        add(u,v); add(v,u);
    }
    cin >> q;
    while(q--)
    {
        int s,t,ox,oy,r;
        cin >> s >> t >> ox >> oy >> r;
        a.clear();
        dfs(s,0);
        int kth = 1;
        for(auto i : a) kth += i > sz[t];
        if(kth <= r) cout << "1\n";
        else cout << "0\n";
    }
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    int c; cin >> c;
    if(c == 1) solve1();
    else if(c == 2) solve2();
    else if(c >= 5 && c <= 8) solve3();
}

// if(s == x)
// {
//     if(oy == 0)
//     {
//         if(r == 1 && t == x) cout << "1\n";
//         else if(r == 2 && t != x) cout << "1\n";
//         else cout << "0\n";
//     }
//     else
//     {

//     }
// }
// else
// {

// }