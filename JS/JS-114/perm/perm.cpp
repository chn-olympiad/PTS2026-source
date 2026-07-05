#include "perm.h"
#include <bits/stdc++.h>
int cc;
void init(int c, int t) {
    cc = c;
    return ;
}
const int N = 105;
int q[N][N];
int vis[N];
int t[N];
int ans[N];
bool f = 0;
std::unordered_map<int, int> mp;
bool check(int k) {
    mp.clear();
    int tmp = 0;
    for(int i = k; i >= 1; i--) {
        mp[t[i]] = 1;
        while(mp[tmp]) {
            tmp++;
        }
        if(tmp != q[i][k])
            return 0;
    }
    return 1;
}
void dfs(int dep, int n) {
    if(dep > n){
        if(!f){
            for(int i = 1; i <= n; i++) {
                ans[i] = t[i];
            }
            f = 1;
        }
        return ;
    }
    for(int i = 0; i <= n - 1; i++) {
        if(!vis[i]) {
            t[dep] = i;
            vis[i] = 1;
            if(check(dep))
                dfs(dep + 1, n);
            vis[i] = 0;
        }
    }
    return ;
}
std::vector<int> perm(int n) {
    f = 0;
    memset(ans, 0, sizeof(ans));
    mp.clear();
    memset(t, 0, sizeof t);
    memset(q, 0, sizeof q);
    memset(vis, 0, sizeof vis);
    for(int i = 1; i <= n; i++) {
        for(int j = i; j <= n; j++) {
            q[i][j] = query(i - 1, j - 1);
        }
    }
    dfs(1, n);
    std::vector<int>
     tmp(n);
    for(int i = 1; i <= n; i++)
        tmp[i - 1] = ans[i];
    return tmp;
    
}
