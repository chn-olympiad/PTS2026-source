#include <bits/stdc++.h>
using namespace std;
const int N = 1e5+9;
const int M = 2009;
int c,n,u,v,m,ox,oy,r,p[N],d[N],a[N],nA,b[N],nB;
vector<int> to[N];
void input()
{
    scanf("%d%d", &c, &n);
    for (int i = 1; i < n; ++i)
    {
        scanf("%d%d", &u, &v);
        to[u].push_back(v);
        to[v].push_back(u);
    }
    scanf("%d", &m);
}
void dfsR1(int u, int fa)
{
    d[u] = d[p[u] = fa] + 1;
    for (auto v : to[u]) if (v != fa) dfsR1(v, u);
}
void addR1(int u, int v, int A)
{
    while (u != v)
    {
        int&t = (d[u] > d[v] ? u : v);
        a[t] += A;
        t = p[t];
    }
    a[u] += A;
}
int queryR1(int u, int v)
{
    int ret = 0;
    while (u != v)
    {
        int&t = (d[u] > d[v] ? u : v);
        ret += (a[t] == 2);
        t = p[t];
    }
    ret += (a[u] == 2);
    return ret;
}
void solveR1()
{
    dfsR1(1, 0);
    while (m--)
    {
        scanf("%d%d%d%d%d", &u, &v, &ox, &oy, &r);
        assert(r == 1);
        int toAdd = 0;
        ++(ox ? toAdd : a[u]);
        ++(oy ? toAdd : a[v]);
        if (toAdd) addR1(u, v, toAdd);
        printf("%d\n", queryR1(u, v));
        if (toAdd) addR1(u, v, -toAdd);
        if (!ox) --a[u];
        if (!oy) --a[v];
    }
}
void getA(int u, int v)
{
    while (u != v)
    {
        int&t = (d[u] > d[v] ? u : v);
        a[++nA] = t;
        t = p[t];
    }
    a[++nA] = u;
}
void getB(int u, int v)
{
    while (u != v)
    {
        int&t = (d[u] > d[v] ? u : v);
        b[++nB] = t;
        t = p[t];
    }
    b[++nB] = u;
}
void solveFlower()
{
    int ctr = 0;
    for (int u = 1; u <= n; ++u) if (to[u].size() > to[ctr].size()) ctr = u;
    dfsR1(ctr, 0);
    while (m--)
    {
        scanf("%d%d%d%d%d", &u, &v, &ox, &oy, &r);
        nA = nB = 0;
        getA(u, ox ? v : u);
        getB(v, oy ? u : v);
        int ans = 0;
        for (int iA = 1; iA <= nA; ++iA) for (int iB = 1; iB <= nB; ++iB)
        {
            u = a[iA]; v = b[iB];
            if (u == v) ++ans;
            else if (u == ctr || v == ctr) ans += (r >= 2);
            else ans += (r >= 3);
        }
        printf("%d\n", ans);
    }
}
int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    input();
    if (c == 1) solveFlower();
    else if (c == 2) solveR1();
    return 0;
}