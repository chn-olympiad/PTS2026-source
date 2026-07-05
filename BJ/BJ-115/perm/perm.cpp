#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
map<pair<int, int>, int> mp;
int C, a[30005];
void init(int c, int t) {
    C = c;
}
int que(int l, int r) {
    if(mp[{l, r}]) return mp[{l, r}];
    //cout << l << " " << r << "\n";
    return mp[{l, r}] = query(l, r);
}
vector<int> perm(int n) {
    mp.clear();
    vector<int> ans;
    set<int> s;
    for(int i = 0; i < n; i++) ans.push_back(-1), s.insert(i);
    int L = 0, R = n - 1, as = 0;
    if(que(0, 0) == 1) {
        as = 0;
        R = L - 1;
    }
    while(L <= R) {
        int mid = L + R >> 1;
        int q = que(0, mid);
        if(q != 0) as = mid, R = mid - 1;
        else L = mid + 1;
    }
    if(C == 11 || C == 12) {
        ans[as] = 0;
        int tl = as, tr = as, nw = 1;
        while(tl != 0 || tr != n - 1) {
            if(tl == 0 || que(tl - 1, tr) == nw) {
                tr++, ans[tr] = nw;
            } else {
                tl--, ans[tl] = nw;
            }
            nw++;
        }
        return ans;
    }
    ans[as] = 0, s.erase(as);
    int tl = as, tr = as, nw = 1;
    while(tl != 0 || tr != n - 1) {
        if(que(0, tr) <= nw) {
            int tp = 0;
            while(tr < n - 1) {
                tr++, tp = que(tl, tr);
                if(tp > nw) break;
            }
            s.erase(tr);
            for(int i = nw + 1; i < tp; i++) {
                auto it = s.lower_bound(tl);
                ans[*it] = i;
                s.erase(it);
            }
            //for(int i = nw + 1; i < tp && ttr < n - 1; i++) ans[++ttr] = i;
            ans[tr] = nw, nw = tp;
        } else {
            int tp = 0;
            while(tl > 0) {
                tl--, tp = que(tl, tr);
                if(tp > nw) break;
            }
            s.erase(tl);
            for(int i = nw + 1; i < tp; i++) {
                auto it = s.lower_bound(tl);
                ans[*it] = i;
                s.erase(it);
            }
            //for(int i = nw + 1; i < tp && ttl > 0; i++) ans[--ttl] = i;
            ans[tl] = nw, nw = tp;
        }
    }
    for(int i = 0; i < n; i++) a[i] = 1;
    for(int i = 0; i < n; i++) if(ans[i] != -1) a[ans[i]] = 0;
    int ttt = 0;
    for(int i = 0; i < n; i++) {
        if(ans[i] != -1) continue;
        while(ttt < n - 1 && !a[ttt]) ttt++;
        ans[i] = ttt, ttt++;
    }
    return ans;
}
