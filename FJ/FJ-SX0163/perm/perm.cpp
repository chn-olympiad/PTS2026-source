# include <bits/stdc++.h>
# include "perm.h"

# define N 30005

using namespace std;

void init(int c, int t) {
    return ;
}

map<pair<int, int>, pair<int, int>> q; 

inline int ask(int l, int r) {
    if (l > r) return - 1;
    if (q[{l, r}].first == 1)
        return q[{l, r}].second;
    else {
        q[{l, r}].first = 1;
        return q[{l, r}].second = query(l, r);
    }
}

int l, r, mid;

int p[N];

priority_queue<int> h;

vector<int> ans;

inline void csh(int n) {
    for (int i = 0; i < n; i ++)
        p[i] = - 1;
    while (h.size()) h.pop();
    ans.clear();
    q.clear();
}

vector<int> perm(int n) {
    csh(n);
    l = 0, r = n - 1;
    while (l < r) {
        mid = (l + r) >> 1;
        if (ask(l, mid) > 0) r = mid;
        else l = mid + 1; 
    }
    p[l] = 0;
    for (int i = 1; i < n; i ++) {
        if (ask(l, r) > i) {
            int top = h.top();
            h.pop();
            p[top] = i;
        }
        else if (ask(0, r) > i) {
            int f = 0, g = l - 1;
            while (f < g) {
                mid = (f + g + 1) >> 1;
                if (ask(mid, n - 1) > i) f = mid;
                else g = mid - 1;
            } 
            for (int j = f + 1; j < l; j ++)
                h.push(j);
            p[f] = i, l = f;
        }
        else {
            int f = r + 1, g = n - 1;
            while (f < g) {
                mid = (f + g) >> 1;
                if (ask(0, mid) > i) g = mid;
                else f = mid + 1;
            }
            for (int j = r + 1; j < f; j ++)
                h.push(j);
            p[f] = i, r = f;
        }
    }
    for (int i = 0; i < n; i ++)
        ans.push_back(p[i]);
    return ans;
}