#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

void init(int c, int t) { }

vector<int> perm(int n) {
    vector<int> w(n), ans(n);
    int p0 = 0;
    for (int i = n - 1; i && !p0; --i) {
        w[i] = query(0, i - 1);
        if (!w[i]) p0 = i;
    }
    for (int i = 0; i < p0; ++i) w[i] = query(i + 1, n - 1);
    vector<int> usd(n);
    for (int i = 0; i < p0; ++i) {
        if (!i || w[i] != w[i - 1]) ans[i] = w[i], usd[w[i]] = 1;
    }
    for (int i = p0 + 1; i < n; ++i) {
        if (i == n - 1 || w[i] != w[i + 1]) ans[i] = w[i], usd[w[i]] = 1;
    }
    vector<int> rem;
    for (int i = 1; i < n; ++i) {
        if (!usd[i]) rem.push_back(i);
    }
    for (int i = p0 - 1, j = p0 + 1, k = 0; k < rem.size(); ++k) {
        while (i >= 0 && ans[i]) --i;
        while (j < n && ans[j]) ++j;
        if (i >= 0 && (j >= n || w[i] < w[j])) ans[i--] = rem[k];
        else ans[j++] = rem[k];
    }
    return ans;
}