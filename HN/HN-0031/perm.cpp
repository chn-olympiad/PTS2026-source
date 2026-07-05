#include "perm.h"
#include <vector>
#include <iostream>

using namespace std;

const int N = 3e4 + 5;

int _C, _T;
int n, a[N], pre[N], suf[N], pos[N];
vector<int> ans;

void init(int c, int t) {
    _C = c;
    _T = t;
}

void clear() {
    for(int i = 0; i < n; i++) {
        a[i] = -1;
        pos[i] = -1;
        pre[i] = suf[i] = 0;
    }
}

int ask(int l, int r) {
    return min((l > 0 ? pre[l - 1] : n), (r < n - 1 ? suf[r + 1] : n));
}

vector<int> perm(int N) {
    n = N;

    clear();

    for(int i = 0; i < n - 1; i++) {
        pre[i] = query(i + 1, n - 1);
        if(pre[i] == 0) {
            break;
        }
    }
    a[0] = pre[0];
    pos[a[0]] = 0;
    pre[n - 1] = 0;
    if(pre[0] != 0) {
        for(int i = 1; i < n; i++) {
            if(pre[i] != pre[i - 1]) {
                a[i] = pre[i];
                pos[a[i]] = i;
            }
        }
    }

    for(int i = n - 1; i > pos[0]; i--) {
        suf[i] = query(0, i - 1);
    }
    a[n - 1] = suf[n - 1];
    pos[a[n - 1]] = n - 1;
    suf[0] = 0;
    if(suf[n - 1] != 0) {
        for(int i = n - 2; ~i; i--) {
            if(suf[i] != suf[i + 1]) {
                a[i] = suf[i];
                pos[a[i]] = i;
            }
        }
    }

    int l = pos[0], r = pos[0];

    for(int i = 1; i < n; i++) {
        if(pos[i] != -1) {
            l = min(l, pos[i]);
            r = max(r, pos[i]);
            continue;
        }
        if(ask(l, r) > i) {
            continue;
        }

        if(ask(0, r) > i) {
            int ll = 0, rr = l - 1;

            while(ll <= rr) {
                int mid = ((ll + rr) >> 1);

                if(ask(mid, r) > i) {
                    ll = mid + 1;
                } else {
                    rr = mid - 1;
                }
            }

            a[rr] = i;
            pos[i] = rr;
            l = rr;
        } else {
            int ll = r + 1, rr = n - 1;

            while(ll <= rr) {
                int mid = ((ll + rr) >> 1);

                if(ask(l, mid) > i) {
                    rr = mid - 1;
                } else {
                    l = mid + 1;
                }
            }

            a[ll] = i;
            pos[i] = ll;
            r = ll;
        }
    }

    l = 1;
    r = n - 2;

    int lv = a[0], rv = a[n - 1];

    for(int i = n - 1; i; i--) {
        if(pos[i] != -1) {
            continue;
        }

        while(a[l] != -1) {
            lv = min(lv, a[l]);
            l++;
        }
        while(a[r] != -1) {
            rv = min(rv, a[r]);
            r--;
        }

        if(lv > rv) {
            a[l] = i;
            l++;
        } else {
            a[r] = i;
            r--;
        }
    }

    ans.resize(n);
    for(int i = 0; i < n; i++) {
        ans[i] = a[i];
    }

    return ans;
}