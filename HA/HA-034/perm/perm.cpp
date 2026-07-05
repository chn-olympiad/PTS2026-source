#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
const int N = 5e4 + 10;
int n, f[N], g[N];
bool vis[N];
vector<int> ans;
set<int> s;
void dfs(int l, int r, int p){
    if(l == 0 && r == n - 1)    return;
    if(f[r] < g[l]){
        auto it = s.lower_bound(l);
        for(int i = p + 1; i < f[r]; i++){
            ans[*it] = i;
            vis[i] = 1;
            it = s.erase(it);
        }
        int ll = r + 1, rr = n - 1;
        while(ll + 1 < rr){
            int mid = (ll + rr) >> 1;
            if(f[mid] == f[r])  ll = mid;
            else    rr = mid;
        }
        if(f[ll] != f[r])   rr = ll;
        vis[f[r]] = 1;
        ans[rr] = f[r];
        s.erase(rr);
        dfs(l, rr, f[r]);
    }
    else{
        auto it = s.lower_bound(l);
        for(int i = p + 1; i < g[l]; i++){
            ans[*it] = i;
            vis[i] = 1;
            it = s.erase(it);
        }
        int ll = 0, rr = l - 1;
        while(ll + 1 < rr){
            int mid = (ll + rr) >> 1;
            if(g[mid] == g[l])  rr = mid;
            else    ll = mid;
        }
        if(g[rr] != g[l])   ll = rr;
        vis[g[l]] = 1;
        ans[ll] = g[l];
        s.erase(ll);
        dfs(ll, r, g[l]);
    }
}
vector<int> perm(int n){
    ::n = n;
    ans.clear();
    s.clear();
    ans = vector<int>(n, 0);
    for(int i = 0; i < n; i++)  vis[i] = 0, f[i] = g[i] = 0;
    g[0] = f[n - 1] = n;
    int l = 0, r = n - 1;
    while(l + 1 < r){
        int mid = (l + r) >> 1, t;
        if(mid == n - 1 || (t = query(0, mid)))  r = mid;
        else    l = mid;
        if(mid != n - 1)    f[mid] = t;
    }
    if(l == 0){
        f[0] = query(0, 0);
        if(f[0])    r = l;
    }
    ans[r] = 0;
    vis[0] = 1;
    for(int i = 0; i < n - 1; i++){
        if(f[i])    continue;
        if(i < r)  continue;
        f[i] = query(0, i);
    }
    for(int i = n - 1; i; i--){
        if(i > r)   continue;
        g[i] = query(i, n - 1);
    }
    for(int i = 0; i < n; i++)  if(i != r)  s.insert(i);
    dfs(r, r, 0);
    for(int i = 0, p = 0; i < n; i++){
        if(i == r)  continue;
        if(ans[i])  continue;
        while(vis[p])   p++;
        ans[i] = p;
        vis[p] = 1;
    }
    return ans;
}