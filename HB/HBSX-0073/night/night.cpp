#include <bits/stdc++.h>

using namespace std;

int t, n, C, m, d;
int a[310], b[310], to[310];
deque<int> c;
bool ok;

void initc()
{
    int i;
    c.clear();
    for (i = 1; i <= n; i++) c.push_back(a[i]);
}

bool cmp()
{
    bool fl = 1;
    int i;
    for (i = 1; i <= m; i++)
        if (c[i - 1] != b[i])
            fl = 0;
    return fl;
}

void dfs(int x)
{
    if (x > d)
    {
        if (cmp())
        {
            ok = 1;
            throw 1;
        }
        return;
    }

    to[x] = 1;
    int x1 = c.front();
    c.pop_front();
    int x2 = c.front();
    c.pop_front();
    c.push_back(x1 ^ x2);
    dfs(x + 1);
    c.pop_back();
    c.push_front(x2);
    c.push_front(x1);

    to[x] = 2;
    x1 = c.back();
    c.pop_back();
    x2 = c.back();
    c.pop_back();
    c.push_front(x1 ^ x2);
    dfs(x + 1);
    c.pop_front();
    c.push_back(x2);
    c.push_back(x1);

}

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    int i;

    cin >> C >> t;
    while (t--)
    {
        cin >> n >> m;
        for (i = 1; i <= n; i++) cin >> a[i];
        for (i = 1; i <= m; i++) cin >> b[i];
        initc();
        d = n - m;
        ok = 0;
        memset(to, 0, sizeof to);
        try
        {
            dfs(1);
        }
        catch (int)
        {
            cout << "Yes\n";
            for (i = 1; i <= d; i++) cout << to[i] << ' ';
            cout << '\n';
            continue;
        }
        cout << "No\n";
    }

    return 0;
}
