#include <iostream>
#include <algorithm>
#include <vector>
#define N 100005
using namespace std;
//I'm leave the door open
struct Node
{
    int id, dep, sz, mdep;
}a[N];

int C, n, m, rt;
int dep[N], mdep[N], sz[N], ff[N][25];
vector<int> v[N];

int func(int x, int y, int r)
{
    if (x == y) return 1;
    if (x == rt) return 2 <= r;
    else
    {
        if (y == rt) return 2 <= r;
        else return 3 <= r;
    }
}
//V
//Johnny Silverhand
void dfs(int x, int fa)
{
    dep[x] = dep[fa] + 1;
    ff[x][0] = fa;
    for (int i = 1; i < 20; i++) ff[x][i] = ff[ff[x][i-1]][i-1];
    for (auto y : v[x])
    {
        if (y == fa) continue;
        dfs(y, x);
        sz[x] += sz[y], mdep[x] = max(mdep[x], mdep[y]);
    }
}

int lca(int x, int y)
{
    if (dep[x] < dep[y]) swap(x, y);
    for (int i = 20; i >= 0; i--) if (dep[ff[x][i]] >= dep[y]) x = ff[x][i];
    if (x == y) return x;
    for (int i = 20; i >= 0; i--) if (ff[x][i] != ff[y][i]) x = ff[x][i], y = ff[y][i];
    return ff[x][0];
}
//CFOP
//(RU'2R'U)2 y'(R'U'R)
//(RUR'F')(RUR'U')(R'F)(...)
//RU'2R'2U'R2U'R'2U'2R
//(RU2R'U')(RUR'U')(RU'R')
//(R2D')(RU2R'D)(RU2R')
int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0),cin.tie(0);
    cin >> C >> n;
    for (int i = 1, x, y; i < n; i++)
    {
        cin >> x >> y;
        v[x].push_back(y), v[y].push_back(x);
    }
    for (int i = 1; i <= n; i++) if (v[i].size() > 1) { rt = i; break; }
    dfs(1, 0);
    cin >> m;
    while (m--)
    {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        if (C == 1)
        {
            vector<int> v1, v2;
            if (ox) 
            {
                if (s == t) v1 = {s};
                else if (s == rt || t == rt) v1 = {s, t};
                else v1 = {s, rt, t};
            }
            else v1 = {s};
            if (oy) 
            {
                if (s == t) v2 = {s};
                else if (s == rt || t == rt) v2 = {s, t};
                else v2 = {s, rt, t};
            }
            else v2 = {t};
            int res = 0;
            for (auto x : v1) for (auto y : v2) res += func(x, y, r);
            cout << res << '\n';
            continue;
        }
        if (r == 1)
        {
            if (ox && oy) cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << '\n';
            else if (ox ^ oy) cout << "1\n";
            else cout << "0\n";
        }
        if (!ox && !oy && r == 2)
        {

        }
        // if (!ox && !oy)
        // {
        //     for (int i = 1; i <= n; i++) a[i] = {i, 0, 0, 0};
        //     dfs(s, 0);
        // }
    }
    return 0;
}
/*
g++ industry.cpp -Wall -O2 -std=c++14 -o industry ; time ./industry
I Really Want To Stay In Your House
*/