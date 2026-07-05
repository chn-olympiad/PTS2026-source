#include "perm.h"
#include <bits/stdc++.h>
#define pb push_back
using namespace std;
void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
    vector<int> ans(n);
    for (int i = 0; i < n; i++) ans[i] = -1;
    int pos[n + 1] = {};
    for (int i = 0; i < n; i++) pos[i] = -1;
    if (query(0, 0) == 1) pos[0] = 0, ans[0] = 0;
    if (pos[0] == -1) {
        int l = 1, r = n - 1;
        while (l < r) {
            int mid = l + r >> 1;
            int x = query(l, mid);
            if (x >= 1) {
                if (l == mid) {
                    pos[0] = l, ans[l] = 0;
                    break;
                } else r = mid;
            } else {
                if (mid + 1 == r) {
                    pos[0] = r, ans[r] = 0;
                    break;
                } else l = mid + 1;
            }
        }
    }
    if (pos[0] == -1) cout << "-1\n";
    int now = 1;
    set<int> st;
    for (int i = pos[0] - 1; ~i; i--) {
        int x = query(i, pos[0]);
        if (ans[i] == -1) st.insert(i);
        if (x > now) {
            if (x > now + 1) {
                queue<int> q;
                for (int j = now + 1; j < x; j++) q.push(j);
                for (auto j : st) {
                    while (!q.empty() && pos[q.front()] != -1) q.pop();
                    if (q.empty()) break;
                    int p = q.front(); q.pop();
                    pos[p] = j, ans[j] = p, st.erase(j);
                }
            }
            pos[now] = i, ans[i] = now, now = x, st.erase(i);
        }
    }
    if (now == 1) {
        st.clear();
        for (int i = pos[0] + 1; i < n; i++) {
            int x = query(pos[0], i);
            if (ans[i] == -1) st.insert(i);
            if (x > now) {
                if (x > now + 1) {
                    queue<int> q;
                    for (int j = now + 1; j < x; j++) q.push(j);
                    for (auto j : st) {
                        while (!q.empty() && pos[q.front()]) q.pop();
                        if (q.empty()) break;
                        int p = q.front(); q.pop();
                        pos[p] = j, ans[j] = p, st.erase(j);
                    }
                }
                pos[now] = i, ans[i] = now, now = x, st.erase(i);
            }
        }
    }
    queue<int> q;
    for (int i = 0; i < n; i++) if (pos[i] == -1) q.push(i);
    for (int i = 0; i < n; i++) if (ans[i] == -1) ans[i] = q.front(), q.pop();
    return ans;
}
