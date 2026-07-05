#include "perm.h"
#include<bits/stdc++.h>
#include<bits/extc++.h>
using namespace std;
using namespace __gnu_pbds;

void init(int c, int t) {
    return;
}
const int maxn = 3e4 + 5;
gp_hash_table<int, int> mp;
int squery(int l, int r) {
    int x = l * maxn + r;
    if (mp.find(x) != mp.end()) return mp[x];
    return mp[x] = query(l, r);
}
// mt19937 rnd(0);
int rnd() {return 0;}
std::vector<int> perm(int n) {
    mp.clear();
    int a[maxn];
    for (int i = 0; i <= n; i ++) a[i] = -1;
    int L, R;
    for (int i = 0; i < n; i ++) {
        int re = squery(i, i);
        if (re) {
            a[i] = 0;
            L = R = i;
            break;
        }
    }
    vector<int> blank;
    for (int i = 1; i < n; ) {
        int u = i;
        // cerr << '*' << L << ' ' << R << ' ' << i << '*' << '\n';
        // for (int i = 0; i < n; i ++) cerr << a[i] << ' ';
        // cerr << '\n';
        int re = squery(L, R);
        while (i < re) {
            int x = blank.back();
            blank.pop_back();
            a[x] = i;
            i ++;
        }
        int l, r, res, d1 = L, d2 = n - R - 1;
        if (!(d1 + d2) || rnd() % (d1 + d2) < L) {
            res = -1, l = 0, r = L - 1;
            while (l <= r) {
                int mid = l + r >> 1;
                if (squery(mid, R) == re) r = mid - 1;
                else l = mid + 1, res = mid;
            }
            if (~res) {
                a[res] = i;
                for (int i = res + 1; i < L; i ++) blank.push_back(i);
                L = res;
                i ++;
                continue;
            }
            res = -1, l = R + 1, r = n - 1;
            while (l <= r) {
                int mid = l + r >> 1;
                if (squery(L, mid) == re) l = mid + 1;
                else r = mid - 1, res = mid;
            }
            if (~res) {
                a[res] = i;
                for (int i = R + 1; i < res; i ++) blank.push_back(i);
                R = res;
                i ++;
                continue;
            }
        }
        else {
            res = -1, l = R + 1, r = n - 1;
            while (l <= r) {
                int mid = l + r >> 1;
                if (squery(L, mid) == re) l = mid + 1;
                else r = mid - 1, res = mid;
            }
            if (~res) {
                a[res] = i;
                for (int i = R + 1; i < res; i ++) blank.push_back(i);
                R = res;
                i ++;
                continue;
            }
            res = -1, l = 0, r = L - 1;
            while (l <= r) {
                int mid = l + r >> 1;
                if (squery(mid, R) == re) r = mid - 1;
                else l = mid + 1, res = mid;
            }
            if (~res) {
                a[res] = i;
                for (int i = res + 1; i < L; i ++) blank.push_back(i);
                L = res;
                i ++;
                continue;
            }
        }
        if (u == i) assert(0);
    }
    vector<int> ans;
    for (int i = 0; i < n; i ++) ans.push_back(a[i]);
    // cerr << '\n';
    return ans;
}
//
// namespace grader {
//     int n, m;
//     std::vector<int> p;
//     int ask(std::vector<int> w) {
//         std::vector<int> s(n);
//         for (int x: w) s[x] = 1;
//         for (int i = 0; i < n; i++)
//             if (!s[i])
//                 return i;
//         return n;
//     }
//     int query(int l, int r) {
//         if (l < 0 or r > n - 1 or l > r) {
//             std::cout << "Invalid operation." << l << ' ' << r << std::endl;
//             exit(0);
//         }
//         m++;
//         // if (!(m % 10)) cerr << '?';
//         int res = ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//         // cerr << '^' << l << ' ' << r << ' ' << res << '^' << '\n';
//         return res;
//     }
// }
// int query (int l, int r) {
//     return grader::query(l, r);
// }

// signed main() {
//     freopen("perm3.in", "r", stdin);
//     int c, t, m = 0;
//     std::cin >> c >> t;
//     init(c, t);
//     for (int i = 1; i <= t; i++) {
//         int n;
//         std::cin >> n;
//         std::vector<int> p(n);
//         for (int j = 0; j < n; j++) std::cin >> p[j];
//         grader::n = n;
//         grader::m = 0;
//         grader::p = p;
//         // cerr << '*';
//         auto q = perm(n);
//         // cerr << '*';
//         if (static_cast<int>(q.size()) != n) {
//             std::cout << "Invalid operation." << std::endl;
//             return 0;
//         }
//         std::vector<int> f(n);
//         for (int j = 0; j < n; j++) {
//             if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
//                 std::cout << "Wrong answer." << std::endl;
//                 return 0;
//             }
//             f[q[j]] = 1;
//         }
//         for (int l = 0; l < n; l++)
//             for (int r = l + 1; r < n; r++) {
//                 int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//                 int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
//                 if (resp != resq) {
//                     std::cout << "Wrong answer." << std::endl;
//                     return 0;
//                 }
//             }
//         m = std::max(m, grader::m);
//     }
//     std::cout << "Correct.\n" << m << std::endl;
//     return 0;
// }
