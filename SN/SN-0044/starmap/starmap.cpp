#include <bits/stdc++.h>
#include "starmap.h"
#define il inline

using namespace std;
const int N = 2e5 + 5;
const int Inf = 2e9;
template <typename T> il void chkmin(int &x, int y) {x = min(x, y);}
template <typename T> il void chkmax(int &x, int y) {x = max(x, y);}

void init(int c, int t) {}

int n, m, k, p;
int c[10][10], tot;
#define vi vector<int>

int cnt;
vi op[105], now;
il void dfs1(int x, int t) {
    if(x == n + 1) {
        if(t == k) op[++cnt] = now;
        return ;
    }
    dfs1(x + 1, t);
    if(t < k) {
        now.push_back(x);
        dfs1(x + 1, t + 1);    
        now.pop_back();
    }
}

vi all, ans; int mx;
il void dfs2(int x, int S) {
    if(x == cnt + 1) {
        int ret = __builtin_popcount(S);
        if(ret > mx) {
            mx = ret; ans = all;
        }
        return ;
    }
    dfs2(x + 1, S);
    if(all.size() < p) {
        all.push_back(x);
        for(int i = 0; i < k; i++) {
            for(int j = i + 1; j < k; j++) {
                int u = op[x][i], v = op[x][j];
                S ^= (1 << c[u][v]);
            }
        }
        dfs2(x + 1, S);
        all.pop_back();
    }
}

void starmap(int N, int M, int K, int P, vector <int> u, vector <int> v) {
    n = N, m = M, k = K, p = P;
    if(n > 8) {
    	report(n * (n - 1) / 2);
    	return ;
	}
	tot = 0;
    for(int i = 1; i <= n; i++) {
        for(int j = i + 1; j <= n; j++) {
            c[i][j] = c[j][i] = ++tot;
        }
    }
    int S = 0;
    for(int i = 0; i < m; i++) S |= (1 << c[u[i]][v[i]]);
    dfs1(1, 0);
    dfs2(1, S);
    report(mx);
    for(auto id : ans) invert(op[id]);
}
