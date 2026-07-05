#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t)
{
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
    report(n * (n - 1) / 2);
    map<pair<int, int>, bool> mp;
    for (int i = 0; i < m; i++) mp[make_pair(u[i], v[i])] = mp[make_pair(v[i], u[i])] = 1;
    for (int i = 1; i <= n; i++)
    {
        for (int j = i + 1; j <= n; j++)
        {
            if (!mp[make_pair(i, j)])
            {
                vector<int> v;
                v.push_back(i);
                v.push_back(j);
                invert(v);
            }
        }
    }
}
