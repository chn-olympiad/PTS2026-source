#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

vector<int> res;

void init(int c, int t) {
    return;
}

int qry(bool d, int x, int n) {
    if (d) {
        if (x == 0) return n;
        return res[x - 1];
    }
    return res[x];
}

std::vector<int> perm(int n) {
    vector<int> ans(n, 0), st;
    res = vector<int>(n, 0);
    int l = 0, r = 0;
    for (int i = n - 2; i >= 0; i--) {
        res[i] = query(0, i);
        if (res[i] == 0) {
            l = r = i + 1;
            break;
        }
    }
    for (int i = l - 1; i >= 0; i--) res[i] = query(i + 1, n - 1);
    res[n - 1] = n;
    int k = 1;
    while (k < n) {
        int h = qry(0, r, n), x;
        if (h > k) {
            while (1) {
                l--;
                x = qry(1, l, n);
                if (x > k) {
                    ans[l] = k;
                    break;
                }
                else st.push_back(l);
            }
        }
        else {
            h = qry(1, l, n);
            while (1) {
                r++;
                x = qry(0, r, n);
                if (x > k) {
                    ans[r] = k;
                    break;
                }
                else st.push_back(r);
            }
        }
        for (int i = k + 1; i < min(x, h); i++) {
            ans[st.back()] = i;
            st.pop_back();
        }
        k = min(x, h);
    }
    return ans;
}

