#include "perm.h"
#include <bits/stdc++.h>

using i64 = long long;
int pc;

void init(int c, int t) {
    pc = c;
    return;
}

std::vector<int> sol_bf(int n) {
    std::vector<int> ans(n);
    std::vector<std::vector<int>> qr(n, std::vector<int>(n));
    for (int l = 0; l < n; ++l) {
        for (int r = l; r < n; ++r) {
            qr[l][r] = query(l, r);
        }
    }
    for (int i = 0; i < n; ++i) {
        ans[i] = i;
    }
    std::vector<uint8_t> used(n + 1);
    auto check = [&] (void) -> bool {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j <= n; ++j) {
                used[j] = 0;
            }
            int cur = 0;
            for (int j = i; j < n; ++j) {
                used[ans[j]] = 1;
                while (used[cur]) ++cur;
                if (cur != qr[i][j]) return false;
            }
        }
        return true;
    };
    do {
        if (check()) return ans;
    } while (std::next_permutation(ans.begin(), ans.end()));
    return ans;
}

std::vector<int> sol_A(int n) {
    std::vector<int> ans(n, -1), qr(n);
    qr[0] = 1;
    for (int i = 1; i < n; ++i) {
        qr[i] = query(0, i);
    }
    std::set<int> st;
    for (int i = 0; i < n; ++i) {
        st.emplace(i);
    }
    ans[0] = 0;
    st.erase(0);
    for (int i = 1; i < n; ++i) {
        if (qr[i] != qr[i - 1]) {
            // ans[i] = qr[i] - 1;
            // for (int j = i - 1, v = ans[i] - 1; j >= last + 1 && v >= qr[i - 1]; --j, --v) {
            //     ans[j] = v;
            // }
            for (int v = qr[i - 1]; v < qr[i]; ++v) {
                auto it = st.upper_bound(i);
                if (it == st.begin()) break;
                --it;
                ans[*it] = v;
                st.erase(it);
            }
        }
    }
    std::vector<uint8_t> used(n);
    for (int i = 0; i < n; ++i) {
        if (ans[i] != -1) used[ans[i]] = 1;
    }
    int cur = n - 1;
    for (int i = 0; i < n; ++i) {
        if (ans[i] == -1) {
            while (cur && used[cur]) --cur;
            ans[i] = cur;
            used[cur] = 1;
        }
    }
    return ans;
}

int test_query(int l, int r) {
    if (l > r) std::swap(l, r);
    return query(l, r);
}

std::pair<int, int> bin_sch1(int l, int r, int q, int v) { // mex [q, mid] \ne v
    if (l > r) return {-1, -1};
    while (l < r) {
        int mid = (l + r) >> 1;
        if (test_query(mid, q) != v) {
            r = mid;
        }
        else {
            l = mid + 1;
        }
    }
    int res = test_query(l, q);
    if (res == v) return {-1, -1};
    return {l, res};
}

std::pair<int, int> bin_sch2(int l, int r, int q, int v) { // mex [mid, q] \ne v
    if (l > r) return {-1, -1};
    while (l < r) {
        int mid = (l + r + 1) >> 1;
        if (test_query(mid, q) != v) {
            l = mid;
        }
        else {
            r = mid - 1;
        }
    }
    int res = test_query(l, q);
    if (res == v) return {-1, -1};
    return {l, res};
}

std::vector<int> sol_bf2(int n) {
    std::vector<int> ans(n, -1);
    int pos = bin_sch1(0, n - 1, 0, 0).first;
    int l = pos, r = pos, v = 1;
    ans[pos] = 0;
    std::set<int> st;
    for (int i = 0; i < n; ++i) {
        st.emplace(i);
    }
    st.erase(pos);
    while (v != n && !(l == 0 && r == n - 1)) {
        std::pair<int, int> x = bin_sch2(0, l - 1, r, v); // {pos, mex}
        if (x.first != -1) {
            for (int cur = v; cur < x.second; ++cur) {
                auto it = st.lower_bound(x.first);
                ans[*it] = cur;
                st.erase(it);
            }
            l = x.first, v = x.second;
            continue;
        }
        x = bin_sch1(r + 1, n - 1, l, v);
        if (x.first == -1) break;
        for (int cur = v; cur < x.second; ++cur) {
            auto it = st.upper_bound(x.first);
            if (it == st.begin()) break;
            --it;
            ans[*it] = cur;
            st.erase(it);
        }
        r = x.first, v = x.second;
    }
    return ans;
}

std::vector<int> perm(int n) {
    // return sol_bf(n);
    if (n <= 10 || (1 <= pc && pc <= 3)) {
        return sol_bf(n);
    }
    else if (9 <= pc && pc <= 10) {
        return sol_A(n);
    }
    return sol_bf2(n);
}
