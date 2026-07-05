#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
template<typename T>
void _db(T x) { cerr << " {" << x << "}"; }
template<typename T, typename ...args>
void _db(T x, args ...tmp) { _db(x), _db(tmp...); }
#define de(...) cerr << "(" << __LINE__ << ") " << #__VA_ARGS__ << " = ", _db(__VA_ARGS__), cerr << endl
#define endl '\n'
const int N = 505;
typedef long long ll;

vector<int> tmp;
void dfs(int x, int S, int cnt)
{
    if (cnt == 0)
    {
        tmp.push_back(S);
        return;
    }
    if (x + 1 == cnt)
    {
        tmp.push_back(S | ((1 << cnt) - 1));
        return;
    }
    dfs(x - 1, S, cnt);
    dfs(x - 1, S | (1 << x), cnt - 1);
}

mt19937 rd(time(0));
bool f[N][N];
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
    tmp.clear();
    dfs(n - 1, 0, k);
    int res = m, stp = -1;
    vector<int> rep;
    int T = 10000000 / tmp.size();
    if (p > tmp.size()) p = tmp.size();
    for (auto &x : u) x--;
    for (auto &y : v) y--;
    while (T--)
    {
        shuffle(tmp.begin(), tmp.end(), rd);
        int now = m;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                f[i][j] = false;
        for (int i = 0; i < m; i++)
            f[u[i]][v[i]] = f[v[i]][u[i]] = 1;
        for (int i = 0; i < p; i++)
        {
            for (int x = 0; x < n; x++)
            {
                if (tmp[i] & (1 << x))
                {
                    for (int y = x + 1; y < n; y++)
                    {
                        if (tmp[i] & (1 << y))
                        {
                            now -= f[x][y];
                            f[x][y] ^= 1;
                            now += f[x][y];
                            f[y][x] = f[x][y];
                        }
                    }
                }
            }
            if (now > res)
            {
                res = now;
                rep = tmp;
                stp = i;
            }
        }
    }
    report(res);
    for (int i = 0; i <= stp; i++)
    {
        vector<int> s;
        for (int x = 0; x < n; x++)
        {
            if (rep[i] & (1 << x))
            {
                s.push_back(x + 1);
            }
        }
        invert(s);
    }
}

void init(int c, int t)
{

}