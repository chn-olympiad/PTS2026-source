#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 510;
int tmp, mp[N][N]; vector<int> ret;
void init(int c, int t)
{
    tmp = c;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
    ret.clear();
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) mp[i][j] = 0;
    for (int i = 0; i < m; i++) mp[u[i]][v[i]] = mp[v[i]][u[i]] = 1;
    while (1)
    {
        int mi = (int)1e9, id = -1;
        for (int i = 0; i < (1<<n); i++)
        {
            int cnt = 0;
            for (int j = 0; j < n; j++)
                if ((i>>j)&1) cnt++;
            if (cnt != k) continue;
            int sum = 0;
            for (int j = 1; j <= n; j++) if ((i>>(j-1))&1)
                for (int k = 1; k < j; k++) if ((i>>(k-1))&1)
                    if (mp[j][k]) sum++;
            if (sum < mi) mi = sum, id = i;
        }
        if (k*(k-1)/2 - mi <= mi) break;
        ret.push_back(id);
        for (int j = 1; j <= n; j++) if ((id>>(j-1))&1)
            for (int k = 1; k < j; k++) if ((id>>(k-1))&1)
            {
                if (mp[j][k]) mp[j][k] = mp[k][j] = 0;
                else mp[j][k] = mp[k][j] = 1;
            }
    }
    int c = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j < i; j++) c += mp[i][j];
    report(c);
    for (auto id : ret)
    {
        vector<int> s;
        for (int i = 0; i < n; i++)
            if ((id>>i)&1) s.push_back(i+1);
        invert(s);
    }
}
