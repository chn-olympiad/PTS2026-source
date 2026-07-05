#include <bits/stdc++.h>

using namespace std;

int n, m, ox, oy, c, t, s, r;

vector<int> V[100010];
bool book[100010];

int S[1010][1010];

bool cmp(int x, int y)
{
    int i;
    int len = min(S[x][0], S[y][0]);
    sort(S[x] + 1, S[x] + S[x][0] + 1, cmp);
    sort(S[y] + 1, S[y] + S[y][0] + 1, cmp);
    for (i = 1; i <= len; i++)
    {
        if (cmp(S[x][i], S[y][i])) return 1;
        if (cmp(S[y][i], S[x][i])) return 0;
    }
    if (S[x][0] < S[y][0]) return 1;
    return 0;
}

void dfs1(int u)
{
    int i;
    if (u != s && V[u].size() == 1)
    {
        S[u][0] = 0;
        return;
    }

    int cnt = 0;
    for (auto v : V[u])
    {
        if (!book[v])
        {
            book[v] = 1;
            dfs1(V[u][i]);
            S[u][++cnt] = v;
        }
    }
    S[u][0] = cnt;
}

int l[100010];

int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int i;
    cin >> c >> n;
    for (i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        V[u].push_back(v);
        V[v].push_back(u);
    }

    cin >> m;
    if (c >= 3 && c <= 11)
        while (m--)
    {
        cin >> s >> t >> ox >> oy >> r;
        memset(S, 0, sizeof S);
        memset(book, 0, sizeof book);
        dfs1(s);
        for (i = 1; i <= n; i++) l[i] = i;
        sort(l + 1, l + n + 1, cmp);
        int ans = 0;
        for (i = n; i >= 1; i--)
        {
            ans++;
            if (l[i] == t) break;
        }
        cout << ans << '\n';
    }

    return 0;
}
