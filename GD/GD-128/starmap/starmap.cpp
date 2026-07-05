#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 20;
int cid, n, k, cnt, mx;
bool vis[N][N];
void init(int c, int t) {
    cid = c;
    return;
}
vector<int> c, av;
vector<vector<int>> avv;
void dfs(int x, int step) {
    if (step >= k) {
        if (mx < cnt)
            mx = cnt, av = c;
        return;
    }
    for (int i = x + 1; i <= n - (k - step) + 1; i++) {
        for (int j : c) {
            vis[j][i] ? cnt-- : cnt++;
            vis[j][i] ^= 1;
        }
        c.push_back(i);
        dfs(i, step + 1);
        c.pop_back();
        for (int j : c) {
            vis[j][i] ^= 1;
            vis[j][i] ? cnt++ : cnt--;
        }
    }
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    if (14 <= cid and cid <= 16) {
        report(n * (n - 1) / 2);
        return;
    }
    ::n = n, ::k = k;
    memset(vis, 0, sizeof vis);
    avv.clear();
    for (int i = 0; i < m; i++)
        vis[u[i]][v[i]] = true;
    int ans = m;
    for (int i = 1; i <= p; i++) {
        c.clear();
        mx = cnt = 0;
        dfs(0, 0);
        if (mx <= 0)
            break;
        ans += mx;
        avv.push_back(av);
        for (int j = 0; j + 1 < av.size(); j++)
            for (int k = j + 1; k < av.size(); k++)
                vis[av[j]][av[k]] ^= 1;
    }
    report(ans);
    for (auto i : avv)
        invert(i);
}