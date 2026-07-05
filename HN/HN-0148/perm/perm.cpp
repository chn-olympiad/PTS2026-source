#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

const int N = 3e4 + 50;

void init(int c, int t) {
    
}

int a[N], pre[N], suf[N];

vector<int> perm(int n) {
    fill(pre + 1, pre + n + 1, -1);
    fill(suf + 1, suf + n + 1, -1);
    pre[n] = suf[1] = n;

    auto ask = [n](int l, int r) {
        // cout << "ask " << l << ' ' << r << '\n';
        // if (l > r) {
        //     assert(false);
        // }
        if (l == 1) {
            return pre[r] != -1 ? pre[r] : pre[r] = query(0, r - 1);
        } else {
            return suf[l] != -1 ? suf[l] : suf[l] = query(l - 1, n - 1);
        }
    };

    int l, r;
    for (int i = n; i >= 1; i--) {
        if (ask(1, i) == 0) {
            l = r = i + 1;
            break;
        }
    }

    fill(a + 1, a + n + 1, -1);
    a[l] = 0;
    vector<int> pos;
    for (int i = 1; i < n; i++) {
        if (ask(1, r) > i && ask(l, n) > i) {
            a[pos.back()] = i;
            pos.pop_back();
        } else if (ask(1, r) > i) {
            l--;
            while (ask(l, n) <= i) {
                pos.push_back(l--);
            }
            a[l] = i;
        } else {
            r++;
            while (ask(1, r) <= i) {
                pos.push_back(r++);
            }
            a[r] = i;
        }
        // cout << l << ' ' << r << '\n';
        // for (int j = 1; j <= n; j++) {
        //     cout << a[j] << ' ';
        // }
        // cout << '\n';
    }

    return vector<int>(a + 1, a + n + 1);
}