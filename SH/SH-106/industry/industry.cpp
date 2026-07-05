#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e5 + 5, MAXN = 2e3 + 5;

struct Node
{
    int id;
    string s;
} str[N];

map <string, bool> mp;
string tmp[N];
vector <int> node[2], g[N];
int c, n, m, r, ox, oy, mid, s[2], par[N], dep[N], f[N][25];

void prep1 (int id, int pos)
{
    if (id == 0)    node[pos].push_back(s[pos]);
    else
    {
        if (s[0] == s[1] && s[0] == mid) node[pos].push_back(mid);
        else if (s[0] == mid || s[1] == mid) 
        {
            node[pos].push_back(s[0]);
            node[pos].push_back(s[1]);
        }
        else
        {
            node[pos].push_back(s[0]);
            node[pos].push_back(s[1]);
            node[pos].push_back(mid);
        }

    }
}

void solve1()
{
    int res = 0;
    node[0].clear(), node[1].clear();
    cin >> s[0] >> s[1] >> ox >> oy >> r;
    prep1 (ox, 0);
    prep1 (oy, 1);
    for (auto rt : node[0])
        for (auto v : node[1])
        {
            if (rt == mid)
            {
                if (v == mid && r >= 1) res++;
                else if (v != mid && r >= 2)    res++;
            }
            else
            {
                if (v == rt && r >= 1)  res++;
                else if (v == mid && r >= 2) res++;
                else if (v != mid && r >= 3)    res++;
            }
        }
    cout << res << "\n";
}

void mian1()
{
    for (int i = 1; i <= n; i++)
        if (g[i].size() != 1)
        {
            mid = i;
            break;
        }
    cin >> m;
    while (m--) solve1();
}

void prep2 (int u, int fa)
{
    par[u] = fa;
    dep[u] = dep[fa] + 1;
    for (int v : g[u])
    {
        if (v == fa)    continue;
        f[v][0] = u;
        for (int i = 1; i <= 20; i++)
            f[v][i] = f[f[v][i - 1]][i - 1];
        prep2 (v, u);
    }
}

int get_lca (int u, int v)
{
    if (dep[u] < dep[v])    swap (u, v);
    for (int i = 20; i >= 0; i--)
        if (dep[f[u][i]] >= dep[v]) u = f[u][i];
    if (u == v) return u;
    for (int i = 20; i >= 0; i--)
        if (f[u][i] != f[v][i]) u = f[u][i], v = f[v][i];
    return f[u][0];
}

void solve2()
{
    int res = 0;
    cin >> s[0] >> s[1] >> ox >> oy >> r;
    if (ox == 0 && oy == 0)
    {
        if (s[0] == s[1])   res++;
        else    res += 0;   
    }
    else if (ox == 0 && oy == 1)    res++;
    else if (ox == 1 && oy == 0)    res++;
    else
    {
        int lca = get_lca (s[0], s[1]);
        int num = dep[s[0]] + dep[s[1]] - dep[lca] - dep[par[lca]];
        res += num;
    }
    cout << res << "\n";
}

void mian2()
{
    prep2 (1, 0);
    cin >> m;
    while (m--) solve2();
}

bool cmp3 (Node xx, Node yy)
{
    return xx.s > yy.s;
}

void prep3 (int u, int fa)
{
    if (u != s[0] && g[u].size() == 1)
    {
        str[u] = {u, "0"};
        return;
    }
    int cur = 0;
    for (int v : g[u])
    {
        if (v == fa)    continue;
        prep3 (v, u);
        tmp[++cur] = str[v].s;
    }
    sort (tmp + 1, tmp + cur + 1, greater <string>());
    str[u].id = u; str[u].s = "";
    for (int i = 1; i <= cur; i++)
        str[u].s += tmp[i];
    str[u].s = "1" + str[u].s + "1";
}

void solve3()
{
    cin >> s[0] >> s[1] >> ox >> oy >> r;
    prep3 (s[0], 0);
    mp.clear();
    for (int i = 1; i <= n; i++)
        mp[str[i].s] = true;
    int pos = mp.size();
    for (auto c : mp)
    {
        string now = c.first;
        if (now == str[s[1]].s)   
        {
            if (pos <= r)   cout << "1\n";
            else    cout << "0\n";
            break;
        }
        pos--;
    }
}

void mian3()
{
    cin >> m;
    while (m--) solve3();
}

signed main()
{   
    freopen ("industry4.in", "r", stdin);
    freopen ("myans.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    cin >> c >> n;
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if (c == 1) mian1();
    else if (c == 2)    mian2();
    else if (c >= 3 && c <= 11)  mian3();
    return 0;
}