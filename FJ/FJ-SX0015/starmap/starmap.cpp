#include "starmap.h"
#include<bits/stdc++.h>
#define rep(i, s, t) for(int i = (s); i <= (t); i ++)
#define per(i, s, t) for(int i = (s); i >= (t); i --)
using namespace std;
template<typename T> void chmin(T& x, T y) { x = min(x, y); }
template<typename T> void chmax(T& x, T y) { x = max(x, y); }

int C;
void init(int c, int t)
{
    C = c;
    return;
}

const int N = 505;
int deg[N];

const int K = 18, A = 1 << K;
int n, m, k, p, ans;

// set<array<int, K>> f;
// bitset<A> anso;
// array<int, K> valid(array<int, K> x)
// {
//     int id[K]{};
//     array<int, K> y{};
//     rep(i, 0, n - 1) id[i] = i;
//     sort(id, id + n, [&](int u, int v) { return __builtin_popcount(x[u]) < __builtin_popcount(x[v]); });
//     rep(i, 0, n - 1) rep(j, 0, n - 1)
//         y[i] |= ((x[id[i]] >> id[j]) & 1) << j;
//     swap(x, y);
//     // rep(i, 0, n - 1)
//     // {
//     //     rep(j, 0, n - 1) cerr << ((x[i] >> j) & 1);
//     //     cerr << endl;
//     // }cerr << "=\n";
//     // rep(i, 0, n - 1)
//     // {
//     //     rep(j, 0, n - 1) cerr << ((y[i] >> j) & 1);
//     //     cerr << endl;
//     // } cerr << endl;

//     return y;
// }

// void dfs(array<int, K> u, bitset<A> o)
// {
//     queue<pair<array<int, K>, bitset<A>>> q;
//     q.push({u, o});
//     f.insert(u);
//     while(q.size())
//     {
//         auto [u, o] = q.front(); q.pop();
//         if(o.count() > p) return;
//         // rep(i, 0, n - 1)
//         // {
//         //     rep(j, 0, n - 1)
//         //         cerr << u[i][j];
//         //     cerr << endl;
//         // } cerr << endl;
//         int res = 0;
//         rep(i, 0, n - 1) res += __builtin_popcount(u[i] >> i + 1);
//         if(ans <= res)
//         {
//             ans = res;
//             anso = o;
//         }
//         rep(i, 0, (1 << n) - 1) if(__builtin_popcount(i) == k)
//         {
//             auto v = u;
//             rep(j, 0, n - 1) if((i >> j) & 1)
//             rep(k, j + 1, n - 1) if((i >> k) & 1)
//                 v[j] ^= 1 << k, v[k] ^= 1 << j;
//             v = valid(v);
//             if(f.count(v)) continue;
//             f.insert(v);
//             auto o2 = o;
//             o2[i] = 1;
//             q.push({v, o2});
//         }
//     }
// }

void starmap(int _n, int _m, int _k, int _p, vector<int> u, vector<int> v)
{
    n = _n, m = _m, k = _k, p = _p;
    // if(C == 0)
    // {
    //     f.clear();
    //     ans = 0; anso = {};
    //     array<int, K> x{};
    //     rep(i, 0, m - 1)
    //         x[u[i] - 1] |= 1 << v[i] - 1, x[v[i] - 1] |= 1 << u[i] - 1;
    //     dfs(x, {});
    //     report(ans);
    //     rep(i, 0, (1 << n) - 1) if(anso[i])
    //     {
    //         vector<int> s;
    //         rep(j, 0, n - 1) if((i >> j) & 1) s.push_back(j + 1);
    //         invert(s);
    //     }
    //     return;
    // }
    if(C == 1)
    {
        int ans = 0;
        vector<int> anso;

        static mt19937 rnd(19260817);
        rep(o, 1, 1500)
        {
            bool g[n][n]{};
            rep(i, 0, m - 1)
                g[u[i] - 1][v[i] - 1] = g[v[i] - 1][u[i] - 1] = 1;
            vector<int> qwq;
            rep(i, 1, p)
            {
                static int id[K];
                rep(j, 0, n - 1) id[j] = j;
                shuffle(id, id + n, rnd);
                int S = 0;
                rep(j, 0, k - 1)
                    S |= 1 << id[j];
                qwq.push_back(S);
                rep(j, 0, k - 1)
                rep(w, 0, k - 1) if(j != w)
                    g[id[j]][id[w]] ^= 1;
                int res = 0;
                rep(j, 0, n - 1) rep(w, j + 1, n - 1)
                    res += g[j][w];
                if(res > ans)
                {
                    ans = res;
                    anso = qwq;
                }
            }
        }
        // cerr << ans << endl;
        report(ans);
        for(int i : anso)
        {
            vector<int> s;
            rep(j, 0, n - 1) if((i >> j) & 1) s.push_back(j + 1);
            invert(s);
        }
        return ;
    }
    rep(i, 1, n) deg[i] = 0;
    rep(i, 0, m - 1)
        deg[u[i]] ++, deg[v[i]] ++;
    int ans = 0;
    // rep(i, 1, n)
    //     cerr << deg[i] << " \n"[i == n];
    rep(i, 1, n)
        if((n - 1 - deg[i]) & 1)
            ans ++;
    report(n * (n - 1) / 2 - ans / 2);

    vector<int> qwq;
    rep(i, 1, n)
        if((n - 1 - deg[i]) & 1)
            qwq.push_back(i);
    static bool vis[N + 5];
    static bool g[N + 5][N + 5];
    rep(i, 1, n) rep(j, 1, n) g[i][j] = 0;
    rep(i, 1, n) vis[i] = deg[i] = 0;
    rep(i, 0, m - 1) g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
    auto do_invert = [&](vector<int> s) {
        invert(s);
        for(int i : s) for(int j : s) if(i != j) g[i][j] ^= 1;
    } ;
    for(int t = 1; t < qwq.size(); t += 2)
    {
        int j = qwq[t - 1], o = qwq[t];

        vector<int> pos;
        vis[j] = 1;
        rep(k, 1, n) if(k != o && !vis[k] && !g[j][k])
            pos.push_back(k);
        if(g[j][o])
        {
            assert(pos.size() & 1);
            do_invert({j, o, pos.back()});
            pos.pop_back();
        }
        int m = pos.size();
        assert(!(m & 1));
        for(int k = 1; k < m; k += 2)
            do_invert({j, pos[k - 1], pos[k]});
        
        pos.clear();
        vis[o] = 1;
        rep(k, 1, n) if(!vis[k] && !g[o][k])
            pos.push_back(k);
        m = pos.size();
        assert(!(m & 1));
        for(int k = 1; k < m; k += 2)
            do_invert({o, pos[k - 1], pos[k]});
    }
    rep(j, 1, n) if(!vis[j])
    {
        vector<int> pos;
        vis[j] = 1;
        rep(k, 1, n) if(!vis[k] && !g[j][k])
            pos.push_back(k);
        int m = pos.size();
        assert(!(m & 1));
        for(int k = 1; k < m; k += 2)
            do_invert({j, pos[k - 1], pos[k]});
    }
}
