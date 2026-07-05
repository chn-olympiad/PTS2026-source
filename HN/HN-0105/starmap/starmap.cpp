#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
int tid;
void init(int c, int t) {
    tid = c;
    return;
}
int n, m, k, p, idx;
vector<int> vec[50005], now;
void dfs(int lst, int t) {
    if (t == k) {
        vec[++idx] = now;
        return ;
    }
    for (int i = lst; i <= n - (k - t) + 1; i++) {
        now.push_back(i);
        dfs(i + 1, t + 1);
        now.pop_back();
    }
}
bool eg[505][505];
bool vis[100005];
void starmap(int N, int M, int K, int P, vector<int> u, vector<int> v) {
    idx = 0, n = N, m = M, k = K, p = P;
    // report invert
    for (int i = 0; i < m; i++)
        eg[u[i]][v[i]] = eg[v[i]][u[i]] = 1;
    dfs(1, 0);
    int ans = m, lst = ans;
    for (int t = 1; t <= idx; t++) {
        for (int i = 1; i <= idx; i++) {
            int res = 0;
            for (int j = 0; j < vec[i].size(); j++) {
                for (int l = j + 1; l < vec[i].size(); l++) {
                    if (eg[vec[i][j]][vec[i][l]])
                        res--;
                    else
                        res++;
                }
            }
            if (res > 0) {
                vis[i] ^= 1;
                for (int j = 0; j < vec[i].size(); j++) {
                    for (int l = j + 1; l < vec[i].size(); l++)
                        eg[vec[i][j]][vec[i][l]] ^= 1, eg[vec[i][l]][vec[i][j]] ^= 1;
                }
                ans += res;
            }
        }
        if (ans == lst)
            break;
        lst = ans;
    }
    report(ans);
    for (int i = 1; i <= idx; i++) {
        if (vis[i])
            invert(vec[i]);
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++)
            eg[i][j] = 0;
    }
    for (int i = 1; i <= idx; i++)
        vis[i] = 0;
}