#include "starmap.h"

#include <algorithm>

namespace STARMAP_DONT_CRUSH_WITH_MY_NAME_I_DONT_WANT_CE
{

using namespace std;

constexpr int MAXN = 505;

inline int popcnt(int x)
{
    return __builtin_popcount(x);
}

int Tid;

int n, m, k;

bool e[MAXN][MAXN];

vector<int> nd;

void solvea()
{
    nd.clear();
    for (int i = 1; i <= n; i++)
    {
        if (count(e[i] + 1, e[i] + n + 1, false) & 1)
        {
            nd.push_back(i);
        }
    }
    report((n * (n - 1) - nd.size()) / 2);
    for (int i = 0; i < nd.size(); i += 2)
    {
        e[nd[i]][nd[i + 1]] ^= 1;
        e[nd[i + 1]][nd[i]] ^= 1;
    }
    for (int i = 1; i <= n; i++)
    {
        int j = 0, k = 0;
        while (true)
        {
            j = find(e[i] + 1, e[i] + n + 1, false) - e[i];
            if (j > n)
            {
                break;
            }
            k = find(e[i] + j + 1, e[i] + n + 1, false) - e[i];
            invert({i, j, k});
            e[i][j] = e[j][i] = true;
            e[i][k] = e[k][i] = true;
            e[j][k] ^= 1;
            e[k][j] ^= 1;
        }
    }
}

void solveb()
{
    report(n * (n - 1) / 2);
    for (int i = 1; i < n; i++)
    {
        for (int j = i + 1; j <= n; j++)
        {
            if (!e[i][j])
            {
                invert({i, j});
            }
        }
    }
}

vector<vector<int>> ops;

vector<int> cvt(int S)
{
    vector<int> res;
    for (int i = 1; i <= n; i++)
    {
        if ((S >> i) & 1)
        {
            res.push_back(i);
        }
    }
    return res;
}

bool chk(vector<int> nd)
{
    int cnt = 0;
    for (int i = 0; i < nd.size(); i++)
    {
        for (int j = i + 1; j < nd.size(); j++)
        {
            if (e[nd[i]][nd[j]])
            {
                cnt--;
            }
            else
            {
                cnt++;
            }
        }
    }
    return cnt > 0;
}

void oper(vector<int> nd)
{
    for (int i = 0; i < nd.size(); i++)
    {
        for (int j = i + 1; j < nd.size(); j++)
        {
            if (e[nd[i]][nd[j]])
            {
                m--;
            }
            else
            {
                m++;
            }
            e[nd[i]][nd[j]] ^= 1;
            e[nd[j]][nd[i]] ^= 1;
        }
    }
}

void solvec()
{
    ops.clear();
    while (true)
    {
        bool ed = true;
        for (int S = 2; S < (1 << (n + 1)); S += 2)
        {
            if (popcnt(S) != k)
            {
                continue;
            }
            vector<int> nd = cvt(S);
            if (chk(nd))
            {
                ops.push_back(nd);
                oper(nd);
                ed = false;
                break;
            }
        }
        if (ed)
        {
            break;
        }
    }
    report(m);
    for (auto nd : ops)
    {
        invert(nd);
    }
}

}

void init(int, int t) {
    STARMAP_DONT_CRUSH_WITH_MY_NAME_I_DONT_WANT_CE::Tid = t;
}

void starmap(int _N, int _M, int _K, int, std::vector<int> _U, std::vector<int> _V) {
    using namespace STARMAP_DONT_CRUSH_WITH_MY_NAME_I_DONT_WANT_CE;
    n = _N, m = _M, k = _K;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            e[i][j] = i == j;
        }
    }
    for (int i = 0; i < _M; i++)
    {
        e[_U[i]][_V[i]] = e[_V[i]][_U[i]] = true;
    }
    if (k == 3)
    {
        return solvea();
    }
    if (k == 2)
    {
        return solveb();
    }
    // report(n * (n - 1) / 2 - k * (k - 1) / 2);
    return solvec();
}
