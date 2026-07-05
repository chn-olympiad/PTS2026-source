#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

bool stt;
const int N = 1e4 + 5;
int _case;
bitset<(int)3e4 + 5> bs;
short _q[N][N];
bool ed;

void init(int c, int t) {
    freopen("perm.in", "r", stdin);
    freopen("perm.out", "w", stdout);
    _case = c;
}

// ostream &operator<<(ostream &os, const vector<int> &p) {
//     os << "p: ";
//     for (int x : p) os << x << ' '; os << '\n';
//     return os;
// }

int qry(int l, int r) {
    if (l > r) return -1;
    if (l < N && r < N) {
        if (_q[l][r] == -1) _q[l][r] = query(l, r);
        return _q[l][r];
    } else return query(l, r);
}
std::vector<int> perm(int n) {
    memset(_q, -1, sizeof(_q));
    bs.reset(), bs.flip();
    vector<int> p(n, -1);
    int l = -1, r = -1;
    for (int i = 0; i < n; i++)
        if (qry(i, i) == 1) { p[l = r = i] = 0, bs.flip(i); break; }
    for (int c = 1; c < n; c++) {
        // cerr << c << " " << bs.count() << '\n';
        bool fl = 0; int idx = -1;
        if (!fl && r - l + 1 > c) {
            if (qry(l, r) > c) {
                idx = bs._Find_next(l - 1), fl = 1;
            }
        }
        if (!fl) {
            int ql = 0, qr = l - 1, id = -1;
            while (ql <= qr) {
                int mid = ql + qr >> 1;
                if (qry(mid, r) > c) ql = mid + 1, id = mid;
                else qr = mid - 1;
            }
            if (id != -1) idx = id, fl = 1;
        }
        if (!fl) {
            int ql = r + 1, qr = n - 1, id = n;
            while (ql <= qr) {
                int mid = ql + qr >> 1;
                if (qry(l, mid) > c) qr = mid - 1, id = mid;
                else ql = mid + 1;
            }
            if (id != n) idx = id, fl = 1;
        }
        p[idx] = c, l = min(l, idx), r = max(r, idx);
        bs.flip(idx);
    }
    // cerr << p;
    return p;
}
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static