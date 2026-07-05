#include "perm.h"
void init(int c, int t) { return; }
std::vector<int> perm(int n) {
    bool flag[30010];
    for(int i = 0; i <= n + 5; i++) flag[i] = 0;
    std::vector<int> g(n, -1);
    int l = 0, r = n - 1;
    while(l < r) {
        int mid = (l + r) >> 1;
        if(!query(l, mid)) l = mid + 1;
        else r = mid;
    }
    int pos = r, num = 1;
    l = r = pos;
    flag[0] = flag[1] = 1;
    g[pos] = 0;
    while(true) {
        int x = l, y = r, d = -1;
        while(true) {
            x--, y++;
            if(x < 0) { x = 0, d = 2; }
            if(y > n - 1) { y = n - 1, d = 1; }
            if(query(x, y) == num) continue;
            if(d != -1) {
                if(d == 1) { l = x; g[x] = num; flag[num] = 1; break; }
                else { r = y; g[y] = num; flag[num] = 1; break; }
            } else if(query(x, r) == num) { r = y; g[y] = num; flag[num] = 1; break; }
            else { l = x; g[x] = num; flag[num] = 1; break; }
        }
        int tmp = num + 1;
        num = query(l, r);
        if(num == n) break;
        for(int i = l; i <= r; i++) {
            if(g[i] != -1) continue;
            while(flag[tmp]) tmp++;
            if(tmp >= num) break;
            g[i] = tmp;
            flag[tmp] = 1;
            tmp++;
        }
    }
    int cnt = 0;
    for(int i = 0; i < n; i++) {
        if(g[i] != -1) continue;
        while(flag[cnt]) cnt++;
        g[i] = cnt++;
        if(cnt >= n) break;
    }
    return g;
}