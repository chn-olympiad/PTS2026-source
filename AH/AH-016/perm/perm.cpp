#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 3e4;
int cas, T, fa[N + 10];
int Find(int x) {
    if(fa[x] == x) return x;
    else return fa[x] = Find(fa[x]);
}
int Nxt(int x) {
    return Find(x);
}
void Del(int x) {
    int nxt = Find(x + 1);
    fa[Find(x)] = nxt;
}
std::vector<int> perm(int n) {
    vector <int> ans;
    for(int i = 1; i <= n; i++) fa[i] = i; 
    for(int i = 1; i <= n; i++) ans.push_back(-1);
    int l = 0, r = n - 1, pos = 0;
    while(l <= r) {
        int mid = (l + r) >> 1;
        if(query(0, mid) >= 1) pos = mid, r = mid - 1;
        else l = mid + 1;
    }
    ans[pos] = 0;
    Del(pos + 1);

    int ll = pos, rr = pos;
    for(int i = 1; i < n; i++) {
        if(query(ll, rr) > i) {
            int w = Nxt(ll + 1);
            ans[w - 1] = i;
            Del(w);
        }
        else if(query(ll, n - 1) > i) {
            int pos = 0, ql = rr + 1, qr = n - 1;
            while(ql <= qr) {
                int mid = (ql + qr) >> 1;
                if(query(ll, mid) > i) pos = mid, qr = mid - 1;
                else ql = mid + 1;
            }
            ans[pos] = i, Del(pos + 1);
            rr = pos;
        }
        else {
            int pos = 0, ql = 0, qr = ll - 1;
            while(ql <= qr) {
                int mid = (ql + qr) >> 1;
                if(query(mid, rr) > i) pos = mid, ql = mid + 1;
                else qr = mid - 1;
            }
            ans[pos] = i, Del(pos + 1);
            ll = pos;
        }
    }
    for(int i = 1; i <= n; i++) fa[i] = 0;
    // for(int i = 0; i < n; i++) cout << ans[i] << ' ';
    // cout << '\n';
    return ans;
}

void init(int cas, int T) {
    return;
}