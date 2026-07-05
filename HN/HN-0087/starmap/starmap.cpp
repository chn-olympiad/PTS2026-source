#include "starmap.h"
#include <bits/stdc++.h>
#define fi first
#define se second
using namespace std;
#define N 10
#define M 30
int cas;
void init(int c, int t) {
    cas = c;
    return;
}
int num, mid, cnt, idx[N][N];
struct
{
    int w[M]; __int128_t id[M];
    inline void clear() {memset(w, 0x00, num << 2);}
    inline void insert(int x, __int128_t p)
    {
        for (int i = num - 1; i != -1; -- i)
            if (x >> i & 1)
            {
                if (w[i]) p ^= id[i], x ^= w[i];
                else return w[i] = x, id[i] = p, void();
            }
    }
} bs;
vector<int> st[75]; pair<int, __int128_t> mx[1 << 14], dis[1 << 14]; queue<int> q;
template <typename T> inline bool ckmax(T &x, T y) {return (x < y) && (x = y, true);}
template <typename T> inline bool ckmin(T &x, T y) {return (x > y) && (x = y, true);}
inline void dfs(int dep, int x, __int128_t id)
{
    if (dep == mid)
    {
        ckmax(mx[(x & (1 << mid + 1) - 1) ^ (1 << mid + 1) - 1], {__builtin_popcount(x >> mid), id});
        return ;
    }
    if (!bs.w[dep]) dfs(dep - 1, x, id);
    else dfs(dep - 1, x, id), dfs(dep - 1, x ^ bs.w[dep], id ^ bs.id[dep]);
}
#undef N
#define N 505
bool ed[N][N];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    if (cas <= 2)
    {
        num = 0;
        for (int i = 1, j; i <= n; ++ i)
            for (j = i + 1; j <= n; ++ j)
                idx[i][j] = idx[j][i] = num ++;
        bs.clear();
        int S = 0;
        for (int i = 0; i < m; ++ i) S |= 1 << idx[u[i]][v[i]];
        cnt = 0;
        for (int s = 0, x; s < 1 << n; ++ s)
            if (__builtin_popcount(s) == k)
            {
                x = 0;
                for (int i = 1, j; i <= n; ++ i)
                    if (s >> i - 1 & 1)
                        for (j = i + 1; j <= n; ++ j)
                            if (s >> j - 1 & 1) x |= 1ll << idx[i][j];
                st[cnt].clear();
                for (int i = 1; i <= n; ++ i)
                    if (s >> i - 1 & 1) st[cnt].push_back(i);
                bs.insert(x, (__int128_t)1 << cnt), ++ cnt;
            }
        for (int s = 0; s < 1 << mid + 1; ++ s) mx[s].fi = -1;
        if (num & 1) mid = num >> 1;
        else mid = (num >> 1) - 1;
        dfs(num - 1, S, 0);
        for (int s = 0; s < 1 << mid + 1; ++ s) dis[s].fi = num + 1;
        for (int s = 0, i; s < 1 << mid + 1; ++ s)
        {
            bool flg = true;
            int x = 0; __int128_t id = 0;
            for (i = 0; i <= mid; ++ i)
                if (s >> i & 1 && !bs.w[i]) {flg = false; break;}
                else if (s >> i & 1) x ^= bs.w[i], id ^= bs.id[i];
            if (!flg) continue;
            ckmin(dis[x], {0, id});
        }
        while (!q.empty()) q.pop();
        for (int s = 0; s < 1 << mid + 1; ++ s)
            if (!dis[s].fi) q.push(s);
        pair<int, __int128_t> ans;
        for (int u; !q.empty();)
        {
            u = q.front(), q.pop();
            if (mx[u].fi >= 0) ckmax(ans, {mx[u].fi + mid + 1 - dis[u].fi, mx[u].se ^ dis[u].se});
            for (int i = 0; i <= mid; ++ i)
                if (ckmin(dis[u ^ 1 << i].fi, dis[u].fi + 1)) dis[u ^ 1 << i].se = dis[u].se, q.push(u ^ 1 << i);
        }
        report(ans.fi);
        for (int i = 0; i < cnt; ++ i)
            if (ans.se >> i & 1) invert(st[i]);
    }
    else
    {
        memset(ed, 0x00, sizeof ed);
        int ans = m;
        for (int i = 0; i < m; ++ i) ed[u[i]][v[i]] = true;
        vector<int> ansa, ansb, ansc; int num = 0;
        for (int l = 1, i, j, o, ct, lst; l <= 6; ++ l)
        {
            lst = ans;
            for (i = 1; i <= n; ++ i)
                for (j = i + 1; j <= n; ++ j)
                    for (o = j + 1; o <= n; ++ o)
                    {
                        ct = (int)(ed[i][j]) + (int)(ed[j][o]) + (int)(ed[i][o]);
                        if (ct <= 1) ans += 3 - (ct << 1), ed[i][j] = !ed[i][j], ed[j][o] = !ed[j][o], ed[i][o] = !ed[i][o], ansa.push_back(i), ansb.push_back(j), ansc.push_back(o), ++ num;
                    }
            if (lst == ans) break;
        }
        report(ans);
        for (int i = 0; i < num; ++ i) invert(vector<int>{ansa[i], ansb[i], ansc[i]});
    }
}