#include <bits/stdc++.h>
#define fi first
#define se second
using namespace std;

typedef pair<int, int> PII;

const int N = 100010, M = 2 * N;

int c;
int n, m;
int h[N], e[M], ne[M], idx;
PII ed[N];
int dep[N], lca[N][21];
int fa[N], sz[N], rnk[N], wnk;
struct Seto
{
    vector<int> v;
    int id;

    bool operator > (const Seto &W) const
    {
        int sz = v.size(), Wsz = W.v.size();
        for (int i = 0; i < min(sz, Wsz); i ++ )
            if (v[i] > W.v[i]) return true;
            else if (v[i] < W.v[i]) return false;
        if (sz > Wsz) return true;
        else return false;
    }
    bool operator < (const Seto &W) const
    {
        int sz = v.size(), Wsz = W.v.size();
        for (int i = 0; i < min(sz, Wsz); i ++ )
            if (v[i] < W.v[i]) return true;
            else if (v[i] > W.v[i]) return false;
        if (sz < Wsz) return true;
        else return false;
    }
    bool operator == (const Seto &W) const
    {
        int sz = v.size(), Wsz = W.v.size();
        if (sz != Wsz) return false;
        for (int i = 0; i < sz; i ++ )
            if (v[i] != W.v[i]) return false;
        return true;
    }
}sto[N];
int seq[N], cnt;
priority_queue<Seto, vector<Seto>, greater<Seto> > q;

void add(int a, int b)
{
    e[idx] = b, ne[idx] = h[a], h[a] = idx ++ ;
}

int get_rank_1(int x, int y, int rt)
{
    if (x == y) return 1;
    if (x == rt) return 2;
    if (y == rt) return 2;
    return 3;
}

void solve_1()
{
    int rt;
    if (n == 2) rt = 1;
    else
    {
        if (ed[1].fi == ed[2].fi || ed[1].fi == ed[2].se) rt = ed[1].fi;
        else if (ed[1].se == ed[2].fi || ed[1].se == ed[2].fi) rt = ed[1].se;
    }

    while (m -- )
    {
        int s, t, ox, oy, r;
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        if (ox == 0 && oy == 0)
        {
            if (get_rank_1(s, t, rt) <= r) puts("1");
            else puts("0");
        }
        else if (ox == 0 && oy == 1)
        {
            int res = 0;
            if (get_rank_1(s, t, rt) <= r) res ++ ;
            if (s != t) if (get_rank_1(s, s, rt) <= r) res ++ ;
            if (s != rt && t != rt && s != t) if (get_rank_1(s, rt, rt) <= r) res ++ ;
            printf("%d\n", res);
        }
        else if (ox == 1 && oy == 0)
        {
            int res = 0;
            if (get_rank_1(s, t, rt) <= r) res ++ ;
            if (s != t) if (get_rank_1(t, t, rt) <= r) res ++ ;
            if (s != rt && t != rt && s != t) if (get_rank_1(rt, t, rt) <= r) res ++ ;
            printf("%d\n", res);
        }
        else
        {
            int res = 0;
            if (s == t)
            {
                if (get_rank_1(s, t, rt) <= r)
                    res ++ ;
            }
            else if (s == rt || t == rt)
            {
                if (get_rank_1(s, s, rt) <= r) res ++ ;
                if (get_rank_1(t, t, rt) <= r) res ++ ;
                if (get_rank_1(s, t, rt) <= r) res ++ ;
                if (get_rank_1(t, s, rt) <= r) res ++ ;
            }
            else
            {
                if (get_rank_1(s, s, rt) <= r) res ++ ;
                if (get_rank_1(t, t, rt) <= r) res ++ ;
                if (get_rank_1(rt, rt, rt) <= r) res ++ ;
                if (get_rank_1(s, t, rt) <= r) res ++ ;
                if (get_rank_1(s, rt, rt) <= r) res ++ ;
                if (get_rank_1(t, rt, rt) <= r) res ++ ;
                if (get_rank_1(t, s, rt) <= r) res ++ ;
                if (get_rank_1(rt, s, rt) <= r) res ++ ;
                if (get_rank_1(rt, t, rt) <= r) res ++ ;
            }
            printf("%d\n", res);
        }
    }
}

void dfs_2(int u)
{
    dep[u] = dep[lca[u][0]] + 1;
    for (int j = 1; j <= 20; j ++ )
        lca[u][j] = lca[lca[u][j - 1]][j - 1];
    for (int i = h[u]; ~i; i = ne[i])
    {
        int j = e[i];
        if (j == lca[u][0]) continue;
        lca[j][0] = u;
        dfs_2(j);
    }
}

int get_lca(int a, int b)
{
    if (dep[a] < dep[b]) swap(a, b);
    for (int k = 20; k >= 0; k -- )
        if (dep[lca[a][k]] >= dep[b])
            a = lca[a][k];
    if (a == b) return a;
    for (int k = 20; k >= 0; k -- )
        if (lca[a][k] != lca[b][k])
            a = lca[a][k], b = lca[b][k];
    return lca[a][0];
}

void solve_2()
{
    dfs_2(1);

    while (m -- )
    {
        int s, t, ox, oy, r;
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        if (ox == 0 && oy == 0)
        {
            if (s == t) puts("1");
            else puts("0");
        }
        else if (ox == 0 && oy == 1) puts("1");
        else if (ox == 1 && oy == 0) puts("1");
        else
        {
            int d = dep[s] + dep[t] - 2 * dep[get_lca(s, t)] + 1;
            printf("%d\n", d);
        }
    }
}

void dfs_3(int u)
{
    int num = 0;
    sto[u].v.clear(), sz[u] = 1, sto[u].id = u;
    for (int i = h[u]; ~i; i = ne[i])
    {
        int j = e[i];
        if (j == fa[u]) continue;
        fa[j] = u;
        dfs_3(j);
        num ++ ;
        sz[u] += sz[j];
    }
    if (!num) q.push(sto[u]);
}

void get_sto()
{
    cnt = 0;
    while (q.size())
    {
        auto t = q.top();
        q.pop();

        int u = t.id, p = fa[u];
        seq[ ++ cnt] = u;
        if (p)
        {
            for (auto j : t.v) sto[p].v.push_back(j);
            sto[p].v.push_back(rnk[u]);
            if (sto[p].v.size() == sz[p] - 1)
            {
                sort(sto[p].v.begin(), sto[p].v.end());
                q.push(sto[p]);
            }
        }
    }

    wnk = 1;
    rnk[cnt] = 1;
    for (int i = cnt - 1; i >= 1; i -- )
        if (sto[seq[i]] == sto[seq[i + 1]]) rnk[seq[i]] = wnk;
        else wnk = rnk[seq[i]] = cnt - i + 1;
}

void solve_3()
{
    while (m -- )
    {
        while (q.size()) q.pop();

        int s, t, ox, oy, r;
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        fa[s] = 0, wnk = 0, dfs_3(s);
        get_sto();
        if (rnk[t] <= r) puts("1");
        else puts("0");
    }
}

int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    memset(h, -1, sizeof h);

    scanf("%d", &c);
    scanf("%d", &n);
    for (int i = 1; i < n; i ++ )
    {
        int a, b;
        scanf("%d%d", &a, &b), ed[i] = {a, b};
        add(a, b), add(b, a);
    }
    scanf("%d", &m);

    if (c == 1) solve_1();
    else if (c == 2) solve_2();
    else solve_3();
    return 0;
}
