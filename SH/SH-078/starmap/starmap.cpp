#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ll;
ll frompair(pair<int, int> p) { return (((ll) p.first) << 32) + p.second; }
ll fromedge(int x, int y) { return frompair({min(x, y), max(x, y)}); }
void init(int c, int t) {}

const int maxn = 505;
unordered_set<int> rG[maxn];
vector<vector<int>> ops;
void revedge(int i, int j)
{
    if (rG[i].count(j))
    rG[i].erase(j), rG[j].erase(i);
    else rG[i].insert(j), rG[j].insert(i);
}
void myinvert(int i, int j, int k)
{
    assert(i != j && j != k && k != i);
    ops.push_back(vector<int>{i, j, k});
    revedge(i, j); revedge(j, k); revedge(i, k);
}
void miadv(vector<int> &ks)
{
    int i, j;
    for (i=0; i<ks.size(); i++)
    for (j=i+1; j<ks.size(); j++)
    revedge(ks[i], ks[j]);
    ops.push_back(ks);
}
int askfor(int pre, int now)
{
    int nxt = 0;
    if (rG[now].size() == 1) return 0;
    for (int x : rG[now])
    if (x != pre) { nxt = x; break; }
    if (nxt) myinvert(pre, now, nxt);
    // printf("askfor pre=%d now=%d nxt=%d\n", pre, now, nxt);
    return nxt;
}
void handle(int now)
{
    // printf("Handling %d\n", now);
    while (rG[now].size() >= 2)
    {
        vector<int> a;
        for (int nxt : rG[now])
        {
            a.push_back(nxt);
            if (a.size() == 2) break;
        }
        myinvert(now, a[0], a[1]);
    }
    // printf("Handling %d step 2\n", now);
    while (rG[now].size() == 1)
    {
        int nxt; for (int x : rG[now]) nxt = x;
        if (askfor(now, nxt) == 0) break;
    }
}
void solve_k3(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
    int i, j;
    for (i=1; i<=n; i++) rG[i].clear();
    unordered_set<ll> nee;
    for (i=0; i<m; i++) nee.insert(fromedge(u[i], v[i]));
    for (i=1; i<=n; i++)
    for (j=1; j<=n; j++)
    if (i != j && nee.count(fromedge(i, j)) == 0)
    rG[i].insert(j);
    ops.clear();
    // printf("Begin handle\n");
    for (i=1; i<=n; i++) handle(i);
    // printf("End handle\n");
    // answer
    nee.clear();
    for (i=1; i<=n; i++)
    for (int nxt : rG[i])
    nee.insert(fromedge(i, nxt));
    report(n*(n-1)/2 - nee.size());
}
//------------------------------------------
void solve_bf(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
    vector<int> pos;
    int i, j, q, r, msk; ops.clear();
    for (i=0; i<(1<<n); i++)
    if (__builtin_popcount(i) == k) pos.push_back(i);
    for (i=1; i<=n; i++) rG[i].clear();
    for (i=0; i<m; i++)
    rG[u[i]].insert(v[i]),
    rG[v[i]].insert(u[i]);
    int maxc = k * (k-1) / 4;
    for (q=0; q<p; q++)
    {
        int cmax = 1e9+7;
        vector<int> cmx;
        for (int msk : pos)
        {
            vector<int> bits; int cm = msk;
            while (cm)
            {
                int ctz = __builtin_ctz(cm);
                cm ^= 1<<ctz; bits.push_back(ctz+1);
            }
            int cnt = 0;
            for (i=0; i<bits.size(); i++)
            for (j=i+1; j<bits.size(); j++)
            if (rG[bits[i]].count(bits[j])) cnt++;
            if (cnt < cmax) cmax = cnt, swap(cmx, bits);
        }
        if (cmax > maxc) break;
        miadv(cmx);
    }
    int sum = 0;
    for (i=1; i<=n; i++) sum += rG[i].size();
    report(sum/2);
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
    if (k == 3) solve_k3(n, m, k, p, u, v);
    else solve_bf(n, m, k, p, u, v);
    for (auto v : ops) invert(v);
}
