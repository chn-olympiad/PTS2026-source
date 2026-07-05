// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
#include "perm.h"
#include <bits/stdc++.h>
// unsigned query(unsigned l, unsigned r);
bool ID___;
void init(int c, int t) {
    srand(20260308u);
    if (c == 11 || c == 12) ID___ = 0;
    else ID___ = 1;
}
std::vector<int> perm(int n) {
    const int LIM = ID___ ? 9 : (n);
    std::map<std::pair<unsigned, unsigned>, unsigned> q;
    std::vector<unsigned> a(n);
    for (unsigned i = 0; i < n; i++) a[i] = -1u;
    unsigned lf = 0, rt = n - 1, mid;
    while (lf < rt) {
        mid = (lf + rt) >> 1;
        unsigned c = query(lf, mid);
        q[{lf, mid}] = c;
        if (c) rt = mid;
        else lf = mid + 1;
    }
    unsigned k = lf;
    q[{k, k}] = 1;
    a[k] = 0;
    std::set<unsigned> s1, s2; // start of blanks
    if (k > 0) s1.insert(k - 1);
    if (k < n-1u) s2.insert(k + 1);
    unsigned l = k, r = k;
    while (0 < l || r < n - 1) {
        unsigned c = q[{l, r}];
        if (!q.count({l, n - 1}) && !q.count({0, r})) {
            if (rand() & 7) q[{l, n - 1}] = query(l, n - 1);
            else q[{0, r}] = query(0, r);
        }
        if (q.count({0, r})) {
            if (q[{0, r}] > c) {
                int cnt = 0;
                while (l > 0 && cnt < LIM) {
                    l--, cnt++;
                    if (!q.count({l, r})) q[{l, r}] = query(l, r);
                    if (q[{l, r}] > c) break;
                }
                if (q[{l, r}] == c) {
                    unsigned m = ceil((sqrt(8 * l + 1) - 1) / 2);
                    for (int i = m; i >= 1; i--) {
                        if (l >= i) {
                            l -= i;
                            if (!q.count({l, r})) q[{l, r}] = query(l, r);
                            if (q[{l, r}] > c) {
                                l += i;
                                for (int j = 1; j <= i; j++) {
                                    l--;
                                    if (!q.count({l, r})) q[{l, r}] = query(l, r);
                                    if (q[{l, r}] > c) break;
                                }
                            }
                        }
                        else {
                            for (int j = 0; j < i; j++) {
                                if (l == 0) break;
                                l--;
                                if (!q.count({l, r})) q[{l, r}] = query(l, r);
                                if (q[{l, r}] > c) break;
                            }
                        }
                        if (q[{l, r}] > c) break;
                    }
                }
                unsigned d = q[{l, r}] - 1u;
                a[l] = c;
                if (l > 0) s1.insert(l - 1u);
                if (s1.count(l)) s1.erase(l);
                unsigned lst = c + 1;
                if (!s1.empty()) {
                    while (!s1.empty() && lst <= d) {
                        unsigned j = *(--s1.end());
                        if (j < l) break;
                        for (; j >= 0 && a[j] == -1u && lst <= d; j--)
                            a[j] = lst++;
                        if (j >= 0 && a[j] == -1u) s1.insert(j);
                        s1.erase(--s1.end());
                    }
                }
                if (!s2.empty()) {
                    while (!s2.empty() && lst <= d) {
                        unsigned j = *(s2.begin());
                        if (j > r) break;
                        for (; j < n && a[j] == -1u && lst <= d; j++)
                            a[j] = lst++;
                        if (j < n && a[j] == -1u) s2.insert(j);
                        s2.erase(s2.begin());
                    }
                }
            }
            else {
                int cnt = 0;
                while (r < n-1 && cnt < LIM) {
                    r++, cnt++;
                    if (!q.count({l, r})) q[{l, r}] = query(l, r);
                    if (q[{l, r}] > c) break;
                }
                if (q[{l, r}] == c) {
                    int m = ceil((sqrt(8 * (n - 1 - r) + 1) - 1) / 2);
                    for (int i = m; i >= 1; i--) {
                        if (r + i < n) {
                            r += i;
                            if (!q.count({l, r})) q[{l, r}] = query(l, r);
                            if (q[{l, r}] > c) {
                                r -= i;
                                for (int j = 1; j <= i; j++) {
                                    r++;
                                    if (!q.count({l, r})) q[{l, r}] = query(l, r);
                                    if (q[{l, r}] > c) break;
                                }
                            }
                        }
                        else {
                            for (int j = 0; j < i; j++) {
                                if (r == n - 1) break;
                                r++;
                                if (!q.count({l, r})) q[{l, r}] = query(l, r);
                                if (q[{l, r}] > c) break;
                            }
                        }
                        if (q[{l, r}] > c) break;
                    }
                }
                unsigned d = q[{l, r}] - 1u;
                a[r] = c;
                if (r < n-1u) s2.insert(r + 1);
                if (s2.count(r)) s2.erase(r);
                unsigned lst = c + 1;
                if (!s1.empty()) {
                    while (!s1.empty() && lst <= d) {
                        unsigned j = *(--s1.end());
                        if (j < l) break;
                        for (; j >= 0 && a[j] == -1u && lst <= d; j--)
                            a[j] = lst++;
                        if (j >= 0 && a[j] == -1u) s1.insert(j);
                        s1.erase(--s1.end());
                    }
                }
                if (!s2.empty()) {
                    while (!s2.empty() && lst <= d) {
                        unsigned j = *(s2.begin());
                        if (j > r) break;
                        for (; j < n && a[j] == -1u && lst <= d; j++)
                            a[j] = lst++;
                        if (j < n && a[j] == -1u) s2.insert(j);
                        s2.erase(s2.begin());
                    }
                }
            }
        }
        else {
            if (q[{l, n - 1}] == c) {
                int cnt = 0;
                while (l > 0 && cnt < LIM) {
                    l--, cnt++;
                    if (!q.count({l, r})) q[{l, r}] = query(l, r);
                    if (q[{l, r}] > c) break;
                }
                if (q[{l, r}] == c) {
                    unsigned m = ceil((sqrt(8 * l + 1) - 1) / 2);
                    for (int i = m; i >= 1; i--) {
                        if (l >= i) {
                            l -= i;
                            if (!q.count({l, r})) q[{l, r}] = query(l, r);
                            if (q[{l, r}] > c) {
                                l += i;
                                for (int j = 1; j <= i; j++) {
                                    l--;
                                    if (!q.count({l, r})) q[{l, r}] = query(l, r);
                                    if (q[{l, r}] > c) break;
                                }
                            }
                        }
                        else {
                            for (int j = 0; j < i; j++) {
                                if (l == 0) break;
                                l--;
                                if (!q.count({l, r})) q[{l, r}] = query(l, r);
                                if (q[{l, r}] > c) break;
                            }
                        }
                        if (q[{l, r}] > c) break;
                    }
                }
                unsigned d = q[{l, r}] - 1u;
                a[l] = c;
                if (l > 0) s1.insert(l - 1u);
                if (s1.count(l)) s1.erase(l);
                unsigned lst = c + 1;
                if (!s1.empty()) {
                    while (!s1.empty() && lst <= d) {
                        unsigned j = *(--s1.end());
                        if (j < l) break;
                        for (; j >= 0 && a[j] == -1u && lst <= d; j--)
                            a[j] = lst++;
                        if (j >= 0 && a[j] == -1u) s1.insert(j);
                        s1.erase(--s1.end());
                    }
                }
                if (!s2.empty()) {
                    while (!s2.empty() && lst <= d) {
                        unsigned j = *(s2.begin());
                        if (j > r) break;
                        for (; j < n && a[j] == -1u && lst <= d; j++)
                            a[j] = lst++;
                        if (j < n && a[j] == -1u) s2.insert(j);
                        s2.erase(s2.begin());
                    }
                }
            }
            else {
                int cnt = 0;
                while (r < n-1 && cnt < LIM) {
                    r++, cnt++;
                    if (!q.count({l, r})) q[{l, r}] = query(l, r);
                    if (q[{l, r}] > c) break;
                }
                if (q[{l, r}] == c) {
                    int m = ceil((sqrt(8 * (n - 1 - r) + 1) - 1) / 2);
                    for (int i = m; i >= 1; i--) {
                        if (r + i < n) {
                            r += i;
                            if (!q.count({l, r})) q[{l, r}] = query(l, r);
                            if (q[{l, r}] > c) {
                                r -= i;
                                for (int j = 1; j <= i; j++) {
                                    r++;
                                    if (!q.count({l, r})) q[{l, r}] = query(l, r);
                                    if (q[{l, r}] > c) break;
                                }
                            }
                        }
                        else {
                            for (int j = 0; j < i; j++) {
                                if (r == n - 1) break;
                                r++;
                                if (!q.count({l, r})) q[{l, r}] = query(l, r);
                                if (q[{l, r}] > c) break;
                            }
                        }
                        if (q[{l, r}] > c) break;
                    }
                }
                unsigned d = q[{l, r}] - 1u;
                a[r] = c;
                if (r < n-1u) s2.insert(r + 1);
                if (s2.count(r)) s2.erase(r);
                unsigned lst = c + 1;
                if (!s1.empty()) {
                    while (!s1.empty() && lst <= d) {
                        unsigned j = *(--s1.end());
                        if (j < l) break;
                        for (; j >= 0 && a[j] == -1u && lst <= d; j--)
                            a[j] = lst++;
                        if (j >= 0 && a[j] == -1u) s1.insert(j);
                        s1.erase(--s1.end());
                    }
                }
                if (!s2.empty()) {
                    while (!s2.empty() && lst <= d) {
                        unsigned j = *(s2.begin());
                        if (j > r) break;
                        for (; j < n && a[j] == -1u && lst <= d; j++)
                            a[j] = lst++;
                        if (j < n && a[j] == -1u) s2.insert(j);
                        s2.erase(s2.begin());
                    }
                }
            }
        }
//        using namespace std;
//        cerr << "l = " << l << ", r = " << r << endl;
//        for (unsigned i : s1) cerr << i << " "; cerr << endl;
//        for (unsigned i : s2) cerr << i << " "; cerr << endl;
//        for (unsigned i : a) cerr << i << " "; cerr << endl;
    }
    std::vector<int> ans;
    for (unsigned i : a) ans.emplace_back(int(i));
//    for (unsigned i : a) std::cerr << i << " "; std::cerr << std::endl;
    return ans;
}
