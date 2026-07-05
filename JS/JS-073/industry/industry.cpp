#include <bits/stdc++.h>
#define cyn cin
using namespace std;

vector <int> to[100001];
int f[100001][20], d[100001];

void sl1()
{
/*    int n, u, v;
    cyn >> n;
    int cnt[n + 1];
    memset(cnt, 0, sizeof cnt);
    for (int i = 1; i < n; i++)
        cyn >> u >> v,
        cnt[u]++,
        cnt[v]++;
    int rt;
    for (int i = 1; i <= n; i++)
        if (cnt[i] == n - 1)
            rt = i;
    int m, s, t, ox, oy, r, cnt;
    cyn >> m;
    while (m--)
    {
        cyn >> s >> t >> ox >> oy >> r;
        if (ox == 0 && oy == 0)
            if (s == rt)
                if (t != rt)
                    cout << (r >= 2) << "\n";
                else

    }*/
}

void df2(int x)
{
    for (int i = 0; i < to[x].size(); i++)
        if (to[x][i] != f[x][0])
            f[to[x][i]][0] = x,
            d[to[x][i]] = d[x] + 1,
            df2(to[x][i]);
}

int lca(int x, int y)
{
    if (d[x] < d[y])
        swap(x, y);
    for (int i = 19; ~i; i--)
        if (d[x] - d[y] >= (1 << i))
            x = f[x][i];
    if (x == y)
        return x;
    for (int i = 19; ~i; i--)
        if (f[x][i] != f[y][i])
            x = f[x][i],
            y = f[y][i];
    return x;
}

void sl2()
{
    int n, u, v;
    cyn >> n;
    for (int i = 1; i < n; i++)
        cyn >> u >> v,
        to[u].push_back(v),
        to[v].push_back(u);
    d[1] = 1;
    df2(1);
    for (int i = 1; i < 20; i++)
        for (int j = 1; j <= n; j++)
            f[j][i] = f[f[j][i - 1]][i - 1];
    int m, s, t, ox, oy, r, cnt, l;
    cyn >> m;
    while (m--)
    {
        cyn >> s >> t >> ox >> oy >> r;
        if (ox == 0 && oy == 0)
            cout << (s == t) << "\n";
        else if (ox == 0 || oy == 0)
            cout << "1\n";
        else
        {
            l = lca(s, t);
            if (l != s && l != t)
                cout << d[s] - d[l] + d[t] - d[l] + 3 << "\n";
            else
                cout << d[s] - d[l] + d[t] - d[l] + 1 << "\n";
        }
    }
}

class ECH
{
public:
    int id, f;
    vector <int> s;
} a[11];

bool cmp(int x, int y)
{
    for (int i = 0; i < min(a[x].s.size(), a[y].s.size()); i++)
        if (cmp(a[x].s[i], a[y].s[i]))
            return 1;
        else if (cmp(a[y].s[i], a[x].s[i]))
            return 0;
    if (a[x].s.size() > a[y].s.size())
        return 1;
    return 0;
}

void df6(int x)
{
    for (int i = 0; i < to[x].size(); i++)
        if (to[x][i] != a[x].f)
            a[to[x][i]].f = x,
            a[x].s.push_back(to[x][i]),
            df6(to[x][i]);
    sort(a[x].s.begin(), a[x].s.end(), cmp);
}

void sl6()
{
    int n, u, v;
    cyn >> n;
    for (int i = 1; i < n; i++)
        cyn >> u >> v,
        to[u].push_back(v),
        to[v].push_back(u);
    int m, s, t, ox, oy, r, cnt;
    cyn >> m;
    while (m--)
    {
        cyn >> s >> t >> ox >> oy >> r;
        for (int i = 1; i <= n; i++)
            a[i].s.clear(),
            a[i].f = -1,
            a[i].id = i;
        df6(s);
        cnt = 1;
        for (int i = 1; i <= n; i++)
            if (cmp(i, t))
                cnt++;
        cout << (cnt <= r) << "\n";
    }
}

int main()
{
    ios::sync_with_stdio(0);
    cyn.tie(0);
    cout.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int c;
    cyn >> c;
    if (c == 1)
    {
        sl1();
        return 0;
    }
    if (c == 2)
    {
        sl2();
        return 0;
    }
    if (c == 5 || c == 6)
    {
        sl6();
        return 0;
    }
    return 0;
}
