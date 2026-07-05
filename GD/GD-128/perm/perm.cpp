#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int cid;
void init(int c, int t) {
    cid = c;
    return;
}
namespace B {
    vector<int> work(int n) {
        vector<int> ans(n);
        int L = 0, R = n - 1;
        while (L != R) {
            int mid = L + R >> 1;
            query(L, mid) > 0 ? R = mid : L = mid + 1;
        }
        for (int i = 1; i < n; i++) {
            if (query(L - 1, R) > i)
                ans[--L] = i;
            else
                ans[++R] = i;
        }
        return ans;
    }
}
namespace C {
    vector<int> work(int n) {
        vector<int> ans(n);
        int L = 0, R = n - 1;
        while (L != R) {
            int mid = L + R >> 1;
            query(L, mid) > 0 ? R = mid : L = mid + 1;
        }
        ans[L] = 0;
        int mx = 0;
        queue<int> q;
        for (int i = 1; i < n; i++) {
            if (i < mx) {
                ans[q.front()] = i;
                q.pop();
                continue;
            }
            if (query(0, R) > i) {
                int l = 0, r = L, mem = 0, flag = 0;
                while (l + 1 < r) {
                    int mid = l + r >> 1;
                    mem = query(mid, R);
                    mem > i ? (l = mid, flag = 1) : (r = mid, flag = 0);
                }
                if (!flag)
                    mem = query(l, R);
                ans[l] = i;
                for (int j = l + 1; j < L; j++)
                    q.push(j);
                L = l;
                mx = max(mx, mem);
            } else {
                int l = R, r = n - 1, mem = 0, flag = 0;
                while (l + 1 < r) {
                    int mid = l + r >> 1;
                    mem = query(L, mid);
                    mem > i ? (r = mid, flag = 1) : (l = mid, flag = 0);
                }
                if (!flag)
                    mem = query(L, r);
                ans[r] = i;
                for (int j = R + 1; j < r; j++)
                    q.push(j);
                R = r;
                mx = max(mx, mem);
            }
        }
        return ans;
    }
}
namespace _n {
    vector<int> work(int n) {
        vector<int> ans(n);
        int L = 0, R = n - 1;
        while (L != R) {
            int mid = L + R >> 1;
            query(L, mid) > 0 ? R = mid : L = mid + 1;
        }
        ans[L] = 0;
        int mx = 0;
        queue<int> q;
        for (int i = 1; i < n; i++) {
            if (i < mx) {
                ans[q.front()] = i;
                q.pop();
                continue;
            }
            if (query(0, R) > i) {
                int l = L, m = 0;
                while (l > 0) {
                    l--;
                    m = query(l, R);
                    if (m > i)
                        break;
                }
                ans[l] = i;
                for (int j = l + 1; j < L; j++)
                    q.push(j);
                L = l;
                mx = max(mx, m);
            } else {
                int r = R, m = 0;
                while (r + 1 < n) {
                    r++;
                    m = query(L, r);
                    if (m > i)
                        break;
                }
                ans[r] = i;
                for (int j = R + 1; j < r; j++)
                    q.push(j);
                R = r;
                mx = max(mx, m);
            }
        }
        return ans;
    }
}
vector<int> perm(int n) {
    if (cid == 11 or cid == 12)
        return B::work(n);
    else if (cid == 13 or cid == 14)
        return C::work(n);
    else
        return _n::work(n);
}