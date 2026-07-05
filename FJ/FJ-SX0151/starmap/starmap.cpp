#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

const int N = 510;

int op;
bool g[N][N];
set<int> ag[N];

void init(int c, int t)
{
    op = c;
}

void add(int a, int b)
{
    g[a][b] ^= 1, g[b][a] ^= 1;
    ag[b].erase(ag[b].find(a));
}

void del(int a, int b)
{
    g[a][b] ^= 1, g[b][a] ^= 1;
    ag[a].insert(b), ag[b].insert(a);
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
    // cout << op << endl;
    if (5 <= op && op <= 7)
    {
        // cout << 1 << endl;
        for (int i = 1; i <= n; i ++ )
            for (int j = 1; j <= n; j ++ )
                g[i][j] = false;
        for (int i = 1; i <= n; i ++ ) ag[i].clear();
        for (int i = 0; i < m; i ++ ) g[u[i]][v[i]] = g[v[i]][u[i]] = true;
        for (int i = 1; i <= n; i ++ )
            for (int j = i + 1; j <= n; j ++ )
            {
                if (g[i][j]) continue;
                ag[i].insert(j), ag[j].insert(i);
            }
        vector<vector<int> > res;
        while (p -- )
        {
            for (int i = 1; i <= n; i ++ )
            {
                if (ag[i].size() >= 2)
                {
                    int t1 = *ag[i].begin(); ag[i].erase(ag[i].begin());
                    int t2 = *ag[i].begin(); ag[i].erase(ag[i].begin());
                    // cout << t1 << ' ' << t2 << endl;
                    add(i, t1), add(i, t2);
                    // cout << t1 << ' ' << t2 << endl;
                    if (g[t1][t2]) m ++ , del(t1, t2);
                    else m += 2, ag[t1].erase(ag[t1].find(t2)), add(t1, t2);
                    // cout << t1 << ' ' << t2 << endl;
                    vector<int> now; now.push_back(t1), now.push_back(t2), now.push_back(i);
                    // cout << t1 << ' ' << t2 << endl;
                    res.push_back(now);
                    // cout << t1 << ' ' << t2 << endl;
                    break;
                }
            }
            // cout << "m = " << m << endl;
        }
        report(res.size());
        // cout << "size = " << res.size() << endl;
        for (auto i : res) invert(i);
    }
}