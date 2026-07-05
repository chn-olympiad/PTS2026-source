#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <queue>
#include <set>
#include <map>
#include <bitset>
#include <functional>
#include <numeric>
#include <ctime>
#include <chrono>
#include <random>
#include <cassert>
#include "starmap.h"

typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double lf;

namespace FastIO
{
    const int MAXSIZE = 1 << 20;
    char buf[MAXSIZE], *p1, *p2;
    #define gc (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, MAXSIZE, stdin), p1 == p2) ? EOF : *p1++)
    template <typename T> inline void read(T &x)
    {
        x = 0; char ch = gc; bool f = 0;
        while (ch < '0' || ch > '9') { if (ch == '-') f = 1; ch = gc; }
        while (ch >= '0' && ch <= '9') x = x * 10 + (ch ^ 48), ch = gc;
        if (f) x = -x;
    }
} using FastIO::read;

using namespace std;

const int MAXN = 510, MAXM = 25e4 + 10;

void init(int c, int t)
{
    return;
}

int n, k;
bitset <MAXN> e[MAXN], tmp;
vector <int> op;
vector <vector <int>> opt;

int st[MAXN], top;

vector <pair <int, int>> g[MAXN];
bool avl[MAXM]; int rk[MAXM], tot;
void dfs(int u)
{
    while (g[u].size())
    {
        int v = g[u].back().first, id = g[u].back().second; g[u].pop_back();
        if (avl[id]) continue;
        avl[id] = 1, dfs(v);
    }
    rk[++tot] = u;
}

vector <int> ss;
map <vector <int>, int> vis;
vector <int> idx[MAXM];
int cnt, pre[MAXM], ops[MAXM];
inline void solve()
{
    ss.clear(), vis.clear();
    for (int i = 1; i <= cnt; i++) pre[i] = ops[i] = 0, idx[i].clear(); cnt = 0;
    for (int s = 0; s < (1 << n); s++) if (__builtin_popcount(s) == k) ss.push_back(s);

    vector <int> e;
    idx[++cnt] = vector <int> (n, 0), vis[idx[1]] = 1;
    for (int u = 1; u <= cnt && cnt <= 1e5; u++)
    {
        e = idx[u];
        for (auto s : ss)
        {
            for (int i = 0; i < n; i++)
                if (s >> i & 1) e[i] ^= s ^ (1 << i);
            if (vis.find(e) == vis.end())
            {
                idx[++cnt] = e, vis[e] = cnt, pre[cnt] = u, ops[cnt] = s;
            }
            for (int i = 0; i < n; i++)
                if (s >> i & 1) e[i] ^= s ^ (1 << i);
        }
    }
    
    int ans = 0, p = -1;
    for (int i = 1; i <= cnt; i++)
    {
        e = idx[i];
        int sum = 0; for (auto x : e) sum += __builtin_popcount(x);
        if (sum && sum > ans) ans = sum, p = i;
    }
    report(ans / 2);
    while (p)
    {
        op.clear();
        for (int i = 0; i < n; i++) if (ops[p] >> i & 1) op.push_back(i + 1);
        if (op.size() == k) invert(op);
        p = pre[p];
    }
}

void starmap(int N, int m, int K, int P, vector <int> U, vector <int> V)
{
    n = N, k = K;
    for (int i = 1; i <= n; i++) e[i].reset();
    for (int i = 0; i < m; i++) e[U[i]].set(V[i]), e[V[i]].set(U[i]);
    if (k == 2)
    {
        report(n * (n - 1) / 2);
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++)
                if (!e[i].test(j)) invert(vector <int> {i, j});
        return;
    }

    opt.clear(), top = 0;
    for (int i = 1; i <= n; i++) if (e[i].count() % 2 != (n - 1) % 2) st[++top] = i;
    
    if (k == 3)
    {
        report(n * (n - 1) / 2 - top / 2);
        for (int i = 1; i <= top; i += 2) e[st[i]].flip(st[i + 1]), e[st[i + 1]].flip(st[i]);
        for (int i = 1; i <= n; i++) g[i].clear();
        int cnt = 0;
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++)
                if (!e[i].test(j)) cnt++, g[i].emplace_back(j, cnt), g[j].emplace_back(i, cnt);
        for (int i = 1; i <= cnt; i++) avl[i] = 0;
        for (int i = 1; i <= n; i++)
        {
            tot = 0, dfs(i);
            if (tot == 1) continue;
            // cout << "calc " << i << ' ' << tot << '\n';
            // for (int i = 1; i <= tot; i++) cout << rk[i] << '\n';
            int u = -1, v = -1;
            for (int j = 3; j <= tot; j++)
            {
                if (u == -1) u = rk[j - 2], v = rk[j - 1];
                if (rk[j] == u) j += 1, u = v = -1;
                else opt.push_back(vector <int> {u, v, rk[j]}), v = rk[j];
            }
        }
        if (opt.size() <= P)
            for (auto x : opt) invert(x);
        return;
    }

    if (n <= 8)
    {
        solve();
        return;
    }


    opt.clear();
    for (int i = n; i > k; i--)
    {
        top = 0;
        for (int j = 1; j < i; j++) if (!e[i].test(j)) st[++top] = j;
        if ((~top & 1) || ((top & 1) && (k & 1)))
        {
            for (int j = 1; j + 1 <= top; j += 2)
            {
                int u = st[j], v = st[j + 1];
                op.clear();
                for (int j = 1, t = k - 2; j < i && t; j++) if (j != u && j != v) op.push_back(j), t--;
                op.push_back(i), op.push_back(u), opt.push_back(op), op[op.size() - 1] = v, opt.push_back(op);
                e[i].flip(u), e[i].flip(v);
                tmp.reset(); for (int j = 0; j < k - 1; j++) tmp.set(op[j]), e[op[j]].flip(u), e[op[j]].flip(v);
                e[u] ^= tmp, e[v] ^= tmp;
            }
        }
        else
        {
            op.clear(), tmp.reset(); for (int j = 1; j <= k - 1; j++) op.push_back(j), tmp.set(j); op.push_back(i), tmp.set(i);
            opt.push_back(op);
            for (auto x : op) e[x] ^= tmp, e[x].reset(x);
            i++;
        }
    }
    int sum = 0;
    for (int i = 1; i <= k; i++)
        for (int j = i + 1; j <= k; j++)
            sum += e[i].test(j);
    if (sum < k * (k - 1) / 2 - sum)
    {
        op.clear(), tmp.reset(); for (int i = 1; i <= k; i++) op.push_back(i), tmp.set(i);
        opt.push_back(op);
        for (auto x : op) e[x] ^= tmp, e[x].reset(x);
    }
    sum = 0;
    for (int i = 1; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
            sum += e[i].test(j);
    report(sum);
    if (opt.size() <= P)
        for (auto x : opt) invert(x);
}