#include <bits/stdc++.h>
#include "perm.h"
#define pb emplace_back
#define pii pair <int, int>
#define chkmx(a, b) (a = max(a, (b)))
#define chkmn(a, b) (a = min(a, (b)))
using namespace std;
const int N = 3e4 + 5;
int C, T, g[N], pos[N];
void init(int c, int t) {
    C = c, T = t;
    return;
}
std::vector<int> perm(int n) {
    memset(pos, -1, sizeof(int) * n);
    vector <int> ans(n, -1);
    g[n] = n;
    int zero = 0;
    pos[0] = 0;
    for (int i = n - 2; i >= 0; i --){
        g[i + 1] = query(0, i);
        if (g[i + 1] != g[i + 2]){
            pos[g[i + 1]] = i + 1;
            if (g[i + 1] == 0){
                zero = i + 1;
                break;
            }
        }
    }
    g[0] = n;
    for (int i = 1; i <= zero; i ++){
        g[i] = query(i, n - 1);
        if (g[i] != g[i - 1]){
            pos[g[i]] = i - 1;
        }
    }
    // for (int i = 0; i < n; i ++) cout << pos[i] << endl;
    int l = -1, r = -1, wl = -1, wr = -1;
    for (int i = 0; i < n; i ++){
        if (pos[i] == -1){
            while (wr < r && ans[wr] != -1) wr ++;
            while (wl > l && ans[wl] != -1) wl --;
            if (wr < r) ans[wr] = i;
            else ans[wl] = i;
            continue;
        }
        if (i == 0) l = wl = wr = r = pos[i];
        chkmx(r, pos[i]), chkmn(l, pos[i]);
        ans[pos[i]] = i;
    }
    // for (auto it : ans) cout << it << ' '; cout << endl;
    return ans;
}

