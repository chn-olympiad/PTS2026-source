#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int MAXN = 3e4 + 5;
int pre[MAXN], suf[MAXN];
int ans[MAXN];
bool vis[MAXN];
void init(int c, int t) {
    return;
}
int get(int l, int r){
    return query(l - 1, r - 1);
}
std::vector<int> perm(int n) {
    memset(pre, 0, sizeof(pre));
    memset(suf, 0, sizeof(suf));
    pre[n] = suf[1] = n;
    int pos = 1;
    for (int i = n - 1; i >= 1; i--){
        pre[i] = get(1, i);
        if (pre[i] == 0){
            pos = i + 1;
            break;
        }
    }
    for (int i = pos; i >= 2; i--){
        suf[i] = get(i, n);
    }
    memset(ans, 0, sizeof(ans));
    ans[pos] = 0;
    for (int i = pos + 1; i <= n; i++){
        if (pre[i] != pre[i - 1]){
            ans[i] = pre[i - 1];
        }
    }
    for (int i = pos - 1; i >= 1; i--){
        if (suf[i] != suf[i + 1]){
            ans[i] = suf[i + 1];
        }
    }
    memset(vis, 0, sizeof(vis));
    for (int i = 1; i <= n; i++){
        vis[ans[i]] = true;
    }
    int l = pos - 1, r = pos + 1;
    for (int i = 0; i < n; i++){
        while (l >= 1 && ans[l]){
            l--;
        }
        while (r <= n && ans[r]){
            r++;
        }
        if (!vis[i]){
            if (l == 0 || (r <= n && pre[r - 1] <= i)){
                ans[r] = i;
            }else{
                ans[l] = i;
            }
            // if (l == 0 || (r <= n && suf[l] > pre[r])){
            //     ans[r] = i;
            // }else{
            //     ans[l] = i;
            // }
        }
    }
    vector<int> res;
    for (int i = 1; i <= n; i++){
        res.push_back(ans[i]);
    }
    return res;
}
