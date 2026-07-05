#include "perm.h"
#include <bits/stdc++.h>

using i64 = long long;

void init(int c, int t) {

}

int query(int l, int r);
int ask(int l, int r) {
    return query(l, r - 1);
}
std::vector<int> perm(int n) {
    int p;
    {
        int l = 0, r = n;
        while (l + 1 < r) {
            int m = (l + r) / 2;
            if (ask(l, m) > 0) r = m;
            else l = m;
        }
        p = l;
    }

    int l = p, r = p + 1, x = 1;

    std::vector<int> ans(n, -1);
    ans[p] = 0;
    std::vector<std::pair<int, int>> num, range;

    while (!(l == 0 && r == n)) {
        // std::cerr << l << ", " << r << ", " << x << "\n";
        if (ask(l, n) > x) {
            int lo = r + 1, hi = n + 1;
            while (lo < hi) {
                int m = (lo + hi) / 2;
                if (ask(l, m) == x) lo = m + 1;
                else hi = m;
            }
            ans[lo - 1] = x;
            int res = ask(l, lo);
            num.emplace_back(x + 1, res);
            x = res;
            r = lo;
            range.emplace_back(l, lo);
        } else {
            int lo = 0, hi = l;
            while (lo < hi) {
                int m = (lo + hi) / 2;
                if (ask(m, r) == x) hi = m;
                else lo = m + 1;
            }
            lo--;
            ans[lo] = x;
            int res = ask(lo, r);
            num.emplace_back(x + 1, res);
            x = res;
            l = lo;
            range.emplace_back(lo, r);
        }
    }
    assert(x == n);

    // for (int i = 0; i < n; i++) std::cerr << ans[i] << " \n"[i == n - 1];

    int L = 0, R = n;
    std::vector<int> wait;
    for (int i = range.size() - 1; i >= 0; i--) {
        for (int j = num[i].first; j < num[i].second; j++) wait.push_back(j);
        while ((i == 0 && L < p) || (i && L < range[i - 1].first)) {
            if (ans[L] == -1) {
                assert(!wait.empty());
                int x = wait.back();
                wait.pop_back();
                ans[L] = x;
            }
            L++;
        }
        while ((i == 0 && R > p + 1) || (i && R > range[i - 1].second)) {
            R--;
            if (ans[R] == -1) {
                assert(!wait.empty());
                int x = wait.back();
                wait.pop_back();
                ans[R] = x;
            }
        }
    }
    // for (int i = 0; i < n; i++) std::cerr << ans[i] << " \n"[i == n - 1];
    assert(wait.empty());

    return ans;
}

// int main() {
//     std::ios::sync_with_stdio(false);
//     std::cin.tie(nullptr);



//     return 0;
// }