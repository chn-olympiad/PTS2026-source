#include <bits/stdc++.h>

using namespace std;

const int N = 1e5 + 5;

map<pair<int, int>, int> mp;
int c, n, m, u[N], v[N];
int s, t, x, y, r;

int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    cin >> c;
    cin >> n;
    for(int i = 1;i < n;++ i)
    {
        cin >> u[i] >> v[i];
        mp[make_pair(u[i], v[i])] = 1;
    }
    cin >> m;

    while(m --)
    {
        cin >> s >> t >> x >> y >> r;
        if(mp.count(make_pair(s, t)) || mp.count(make_pair(t, s)))
        {
            cout << "1\n";
        }else
        {
            cout << "0\n";
        }
    }

    return 0;
}
/*
#include <bits/stdc++.h>

using namespace std;

const int N = 2005;

int c, n, m, u[N], v[N];
vector<vector<int> > e(N);
int s, t, x, y, r;
int depth[N][N];

void dfs(int root, int p, int fa, int dep)
{
    depth[root][p] = dep;
    for(int i = 0;i < e[p].size();++ i)
    {
        if(e[p][i] != fa) dfs(root, e[p][i], p, dep + 1);
    }
}

int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    cin >> c >> n;

    for(int i = 1;i < n;++ i)
    {
        cin >> u[i] >> v[i];
        e[u[i]].push_back(v[i]);
        e[v[i]].push_back(u[i]);
    }

    for(int i = 1;i <= n;++ i)
    {
        dfs(i, i, 0, 1);
    }

    cin >> m;

    while(m --)
    {
        cin >> s >> t >> x >> y >> r;
        int cnt = 0;
        for(int i = 1;i <= n;++ i)
        {
            if(abs(depth[i][s] - depth[i][t] + 1) <= r)
            {
                cnt = 1;
                break;
            }
        }
        cout << cnt << '\n';
    }

    return 0;
}

*/
