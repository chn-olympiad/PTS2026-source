#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

using i64 = long long;
using u64 = unsigned long long;

constexpr int N = 3e4 + 6;
constexpr i64 inf = 1e9 + 6;

struct uf {
    int il, ir;
};

int idx0;
int tp[N];
vector<int> ans;
uf p[N];
bitset<N> st[N];

void init(int c, int t) {
    return;
}

vector<int> perm(int n) {
    ans.clear();
    ans.resize(n, inf);
    idx0 = 0;
    for (int i = 0; i < n; i++) {
        tp[i] = 0;
        p[i].il = p[i].ir = 0;
        for (int j = 0; j < n; j++) {
            st[i][j] = 0;
        }
    }
    int l0 = 0, r0 = n - 1;
    while (l0 <= r0) {
        int mid = (l0 + r0) >> 1;
        if (query(0, mid) >= 1) {
            idx0 = mid;
            r0 = mid - 1;
        } else {
            l0 = mid + 1;
        }
    }
    ans[idx0] = 0;
    for (int i = 0; i < n; i++) {
        p[i].il = p[i].ir = -1;
    }
    int ll = idx0, rr = idx0, mex = 1;
    while (ll != 0 || rr != n - 1) {
        if (query(0, rr) > mex) {
            int l = 0, r = ll - 1, pos = -1;
            int q, qq;
            while (l <= r) {
                int mid = (l + r) >> 1;
                q = query(mid, rr);
                if (q > mex) {
                    qq = q;
                    pos = mid;
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
            ans[pos] = mex;
            ll = pos;
            for (int i = mex + 1; i <= qq - 1; i++) {
                p[i].il = ll + 1;
                p[i].ir = rr - 1;
            }
            mex = qq;
        } else {
            int l = rr + 1, r = n - 1, pos = -1;
            int q, qq;
            while (l <= r) {
                int mid = (l + r) >> 1;
                q = query(ll, mid);
                if (q > mex) {
                    qq = q;
                    pos = mid;
                    r = mid - 1;
                } else {
                    l = mid + 1;
                }
            }
            ans[pos] = mex;
            rr = pos;
            for (int i = mex + 1; i <= qq - 1; i++) {
                p[i].il = ll + 1;
                p[i].ir = rr - 1;
            }
            mex = qq;
        }
    }
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        if (ans[i] == inf) {
            cnt++;
        }
    }
    vector<int> space;
    for (int i = 0; i < n; i++) {
        if (ans[i] == inf) {
            space.push_back(i);
        }
    }
    for (int i = 0; i < (int)space.size(); i++) {
        tp[space[i]] = i;
    }
    for (int i = 0; i < n; i++) {
        if (p[i].il != -1 && p[i].ir != -1) {
            int il, ir;
            for (int j = p[i].il; j <= p[i].ir; j++) {
                if (ans[j] == inf) {
                    il = tp[j];
                    break;
                }
            }
            for (int j = p[i].ir; j >= p[i].il; j--) {
                if (ans[j] == inf) {
                    ir = tp[j];
                    break;
                }
            }
            p[i].il = il;
            p[i].ir = ir;
        }
    }
    vector<int> lft;// sheng xia de shu zi
    for (int i = 0; i < n; i++) {
        if (p[i].il != -1 && p[i].ir != -1) {
            lft.push_back(i);
            for (int j = p[i].il; j <= p[i].ir; j++) {
                st[i][j] = 1;
            }
        }
    }
    sort(lft.begin(), lft.end(), [&](int x, int y) {
        return p[x].ir - p[x].il + 1 < p[y].ir - p[y].il + 1;
    });

    for (int i = 0; i < (int)lft.size(); ) {
        for (int j = i; j < i + st[lft[i]].count() && j < lft.size(); j++) {
            st[lft[j]] = st[lft[i]];
        }
        for (int j = i + st[lft[i]].count(); j < (int)lft.size(); j++) {
            st[lft[j]] ^= st[lft[i]];
        }
        i = i + st[lft[i]].count();
    }

    for (int i : lft) {
        for (int j = 0; j < n; j++) {
            if (st[i][j]) {
                if (ans[space[j]] == inf) {
                    ans[space[j]] = i;
                    break;
                }
            }
        }
    }

    return ans;
}
