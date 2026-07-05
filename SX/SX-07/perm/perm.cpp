#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {
    return;
}
std::vector<int> ans;
bool flag[100005], flag2[100005];
int id0, f[100005], g[100005];
std::vector<int> perm(int n) {
    ans.clear();
    for(int i = 0; i <= n; ++i) flag[i] = false;
    for(int i = 0; i <= n; ++i) flag2[i] = false;
    int now = n;
    for(int i = 2; i <= n; ++i) {
        int res = query(i - 1, n - 1);
        if(res < now) {
            f[i - 1] = res;
            flag[i - 1] = true;
            flag2[res] = true;
            if(res == 0) {
                id0 = i - 1;
                break;
            }
            now = res;
        }
        if(i == n) {
            id0 = n;
            flag[n] = true;
            flag2[0] = true;
            f[n] = 0;
        }
    }
    now = n;
    for(int i = n - 1; i >= 1; --i) {
        if(flag[i + 1]) break;
        int res = query(0, i - 1);
        if(res < now) {
            f[i + 1] = res;
            flag[i + 1] = true;
            flag2[res] = true;
            now = res;
        }
    }
    g[1] = f[1];
    g[n] = f[n];
    for(int i = 2; i <= id0; ++i) {
        if(flag[i]) {
            g[i] = f[i];
        }
        else    g[i] = g[i - 1];
    }
    for(int i = n - 1; i > id0; --i) {
        if(flag[i]) g[i] = f[i];
        else    g[i] = g[i + 1];
    }
    int pt = 1;
    for(int i = id0 - 1; i >= 1; --i) {
        if(flag[i]) continue;
        while(pt < n && (pt < g[i] || flag2[pt]))  ++pt;
        if(pt >= n) break;
        flag2[pt] = true;
        flag[i] = true;
        f[i] = pt;
    }
    pt = 1;
    for(int i = id0 + 1; i <= n; ++i) {
        if(flag[i]) continue;
        while(pt < n && (pt < g[i] || flag2[pt]))  ++pt;
        if(pt >= n) break;
        flag2[pt] = true;
        flag[i] = true;
        f[i] = pt;
    }
    for(int i = 1; i <= n; ++i) ans.push_back(f[i]);
    return ans;
}