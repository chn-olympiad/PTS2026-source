// CHECK IO!!!!!!!
// CHECK IO!!!!!!!
// CHECK IO!!!!!!!

#include "starmap.h"
#include <bits/stdc++.h>

#define log(...) fprintf(stderr, __VA_ARGS__)

using namespace std;

void init(int c, int t)
{

}

const int N = 510, M = N * (N - 1) / 2;
int n, m, k, p, uer[M], ver[M];

int g[N][N], deg[N];

namespace sub
{

#define pcnt(x) __builtin_popcountll(x)
    const int N = 18, D = N * (N - 1) / 2 + 1;
    typedef bitset<D> vec;

    int g[N][N], deg[N], id[N][N];
    // void print(const vec& v)
    // {
    //     for (int i = 0; i < n; i++)
    //         for (int j = i + 1; j < n; j++)
    //             if (v[id[i][j]]) log("(%d, %d)\n", i, j);
    // }

    vec b[D], c[D];
    vector<int> real[D];

    bool ins(vec v, int p, vector<int> val)
    {
        vec cur = 0; cur.set(p);
        for (int i = 0; i < D; i++)
        {
            if (!v[i]) continue;
            if (!b[i].any())
            {
                b[i] = v, c[i] = cur, real[p] = val;
                return true;
            }
            v ^= b[i], cur ^= c[i];
        }
        return false;
    }

    void solve()
    {
        for (int i = 0; i < D; i++) b[i] = c[i] = 0, real[i].clear();
        int cn2 = n * (n - 1) / 2;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                g[i][j] = (i != j);
        for (int i = 1; i <= cn2 - m; i++)
            g[uer[i] - 1][ver[i] - 1] = g[ver[i] - 1][uer[i] - 1] = 0;
        // log("n = %d, k = %d\n", n, k);
        for (int i = 0; i < n; i++)
        {
            deg[i] = 0;
            for (int j = 0; j < n; j++) deg[i] += g[i][j];
        }
        for (int i = 0, t = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                id[i][j] = id[j][i] = t, t++;
        int dim = 0;
        for (int i = 0; i < (1 << n); i++)
        {
            if (pcnt(i) != k) continue;
            vec all = 0;
            for (int j = 0; j < n; j++)
                for (int k = j + 1; k < n; k++)
                    if (((i >> j) & 1) && ((i >> k) & 1)) all[id[j][k]] = 1;
            vector<int> tv;
            for (int b = 0; b < n; b++)
                if ((i >> b) & 1) tv.push_back(b + 1);
            bool res = ins(all, dim, tv);
            dim += res;
        }

        vec tar = 0, cur = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if (g[i][j]) cur[id[i][j]] = 1;

        if (k % 4 == 2)
        {
        }
        else if (k % 4 == 0)
        {
            if (m & 1) 
            {
                tar.set(0);
            }
            else;
        }
        else if (k % 4 == 3)
        {
            int codd = 0;
            vector<int> odds;
            for (int i = 0; i < n; i++) 
                if (deg[i] & 1) odds.push_back(i), codd += (deg[i] & 1);
            for (int i = 0; i < codd; i += 2)
            {
                tar.set(id[odds[i]][odds[i + 1]]);
            }
        }
        else
        {
            int codd = 0, any = 0;
            vector<int> odds;
            for (int i = 0; i < n; i++) 
                if (deg[i] & 1) odds.push_back(i), codd += (deg[i] & 1);
            any = codd > 0;
            // log("\n");
            int trem = codd / 2;
            if (trem % 2 != m % 2) 
            {
                if (any) 
                {
                    for (int i = 0; i < codd; i += 2)
                    {
                        tar.set(id[odds[i]][odds[i + 1]]);
                    }
                    if (codd >= 4)
                    {
                        tar.reset(id[odds[2]][odds[3]]), tar.set(id[odds[0]][odds[2]]), tar.set(id[odds[0]][odds[3]]);
                    }
                    else
                    {
                        int x = -1;
                        for (int i = 0; i < n; i++)
                        {
                            if (deg[i] & 1);
                            else
                            {
                                x = i;
                                break;
                            }
                        }
                        assert(x != -1);
                        tar.reset(id[odds[0]][odds[1]]), tar.set(id[odds[0]][x]), tar.set(id[odds[1]][x]);
                    }
                }
                else 
                {
                    tar.set(id[0][1]), tar.set(id[1][2]), tar.set(id[2][0]);
                }
            }
            else
            {
                for (int i = 0; i < codd; i += 2)
                {
                    tar.set(id[odds[i]][odds[i + 1]]);
                }
            }
        }
        tar ^= cur;
        // log("tar, k = %d, dim = %d: ", k, dim); print(tar);
        vec used = 0;
        for (int i = 0; i < D; i++)
        {
            if (!b[i].any()) 
            {
                assert(!tar[i]);
                continue;
            }
            if (!tar[i]) continue;
            tar ^= b[i], used ^= c[i];
        }
        for (int i = 0; i < D; i++)
            if (used[i])
            {
                invert(real[i]);
            }
    }
}

namespace k3
{


    void op(vector<int> s)
    {
        // printf("op: "); for (int x : s) printf("%d ", x); puts("");
        for (int x : s)
            for (int y : s)
                if (x != y) g[x][y] ^= 1;
        invert(s);
    }

    void solve()
    {
        vector<int> odd, even;
        for (int i = 1; i <= n; i++)
            if (deg[i] & 1) odd.push_back(i);
            else even.push_back(i);
        if (odd.empty())
        {
            for (int i = 1; i <= n; i++)
            {
                vector<int> adj;
                for (int j = i + 1; j <= n; j++)
                    if (g[i][j]) adj.push_back(j);
                assert(adj.size() % 2 == 0);
                for (int t = 0; t < adj.size(); t += 2)
                {
                    int x = adj[t], y = adj[t + 1];
                    op({i, x, y});
                }
            }
        }
        else
        {
            int x = odd[0];
            for (int y : even)
                for (int z : even)
                    if (g[y][z]) op({x, y, z});
            for (int i : even)
            {
                vector<int> adj;
                for (int j = 1; j <= n; j++)
                    if (g[i][j]) adj.push_back(j);
                assert(adj.size() % 2 == 0);
                for (int t = 0; t < adj.size(); t += 2)
                {
                    int x = adj[t], y = adj[t + 1];
                    op({i, x, y});
                }
            }
            for (int y : odd)
                for (int z : odd)
                    if (g[y][z] && z != x && y != x) op({x, y, z});
            vector<int> adj;
            for (int j = 1; j <= n; j++)
                if (g[x][j]) adj.push_back(j);
            for (int t = 0; t + 1 < adj.size(); t += 2)
            {
                int a = adj[t], b = adj[t + 1];
                op({x, a, b});
            }
        }
    }
}

void solve()
{
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            g[i][j] = (i != j);
    for (int i = 1; i <= m; i++)
        g[uer[i]][ver[i]] = g[ver[i]][uer[i]] = 0;
    int cn2 = n * (n - 1) / 2, ori = m;
    m = cn2 - m;
    // log("n = %d, k = %d\n", n, k);
    for (int i = 1; i <= n; i++)
    {
        deg[i] = 0;
        for (int j = 1; j <= n; j++) deg[i] += g[i][j];
    }
    if (k % 4 == 2)
    {
        report(cn2);
    }
    else if (k % 4 == 0)
    {
        if (m & 1) 
        {
            report(cn2 - 1);
        }
        else report(cn2);
    }
    else if (k % 4 == 3)
    {
        int codd = 0;
        for (int i = 1; i <= n; i++) codd += (deg[i] & 1);
        report(cn2 - codd / 2);
    }
    else
    {
        int codd = 0, any = 0;
        for (int i = 1; i <= n; i++) codd += (deg[i] & 1), any |= (deg[i] & 1); // log("%d", deg[i] & 1);
        // log("\n");
        int trem = codd / 2;
        if (trem % 2 != m % 2) 
        {
            if (any) report(cn2 - trem - 1);
            else report(cn2 - trem - 3);
        }
        else report(cn2 - trem);
    }
    if (k == 3) return k3::solve();
    if (n <= 18) return sub::solve();
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
    ::n = n, ::m = m, ::k = k, ::p = p;
    for (int i = 1; i <= m; i++) uer[i] = u[i - 1], ver[i] = v[i - 1];
    solve();
}
