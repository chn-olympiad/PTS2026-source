#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

template <class T> ostream& operator<< (ostream& out, const vector<T>& v) {
    out << '[';
    for (int i = 0, n = v.size(); i < n; i++) out << v[i] << (i == n - 1 ? "" : ", ");
    return out << ']';
}
template <class T1, class T2> ostream& operator<< (ostream& out, const pair<T1, T2>& p) {
    return out << '(' << p.first << ", " << p.second << ')';
}
template <class T1, class T2> istream& operator>> (istream& in, pair<T1, T2>& p) {
    return in >> p.first >> p.second;
}
#undef assert
#ifdef SPN_LOCAL
#define assert(x) ((x) ? void() : (cerr << "Assertion Failed on Line " << __LINE__ << endl, exit(0)))
void _o(auto&& ...x) {int f = 1; ((cerr << (f ? "" : ", ") << x, f = 0), ...);}
#define mdebug(...) (cerr << "On Line " << __LINE__ << ": {" << #__VA_ARGS__ << "} = [", _o(__VA_ARGS__), cerr << "]\n")
#define debug(x) (cerr << "On Line " << __LINE__ << ": " << #x << " = " << (x) << endl)
#else
#define assert(x) void()
#define mdebug(...) void()
#define debug(x) void()
#endif // SPN_LOCAL

int num;

void init(int c, int t) {num = c;}

vector<int> perm(int n) {
    if (1 <= num && num <= 3) {  // 15pts
        int x = query(1, n - 1), y = query(0, n - 2);
        // x ... y
        // mdebug(x, y);
        vector<int> vec;
        for (int i = 0; i < n; i++) if (i != x && i != y) vec.emplace_back(i);
        vector<vector<int>> mem(n, vector<int>(n));
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) mem[i][j] = query(i, j);
        }
        do {
            // debug(vec);
            bool flag = true;
            vector<int> cur = vec;
            cur.insert(cur.begin(), x), cur.emplace_back(y);
            for (int i = 0; i < n; i++) {
                bitset<20> bs; bs.set();
                for (int j = i; j < n; j++) {
                    bs[cur[j]] = 0;
                    if (mem[i][j] != bs._Find_first()) flag = false;
                }
            }
            if (flag) return cur;
        } while (next_permutation(vec.begin(), vec.end()));
        assert(false);
        return {};
    }
    if (num == 11 || num == 12) {   // 10pts
        // like V-shape, we can do prefix min 
        // query: n (strictly)
        vector<int> res(n, -1);
        int k = -1;
        for (int i = 0; i < n - 1; i++) {
            res[i] = query(i + 1, n - 1);
            if (i != 0 && res[i] == res[i - 1]) {res[i] = -1, k = i; break;}
        }
        if (k == -1) return res.back() = 0, res;
        for (int i = n - 1; i > k; i--) res[i] = query(0, i - 1);
        vector<int> vis(n);
        for (int i = 0; i < n; i++) if (res[i] != -1) vis[res[i]] = 1;
        int p = find(vis.begin(), vis.end(), 0) - vis.begin();
        for (int i = 0; i < n; i++) if (res[i] == -1) res[i] = p;
        return res;
    }
    // 2n-2
    // for 4 ~ 8 : 25 * 0.80 = 20pts
    // for 9, 10 and 13 ~ 20: 50 * 0.50 = 25pts
    // totally: 70pts
    vector<int> pre(n), suf(n), res(n, -1);
    for (int i = 0; i < n - 1; i++) pre[i] = query(i + 1, n - 1);
    for (int i = n - 1; i >= 1; i--) suf[i] = query(0, i - 1);
    // pre[n - 1] = n, suf[0] = n;
    for (int i = 0; i < n - 1; i++) {
        if (i == 0 || pre[i] != pre[i - 1]) res[i] = pre[i];
    }
    for (int i = n - 1; i >= 1; i--) {
        if (i == n - 1 || suf[i + 1] != suf[i]) res[i] = suf[i];
    }
    // debug(res);
    set<int> q;
    vector<int> vis(n);
    for (int i = 0; i < n; i++) if (res[i] != -1) vis[res[i]] = 1;
    for (int i = 0; i < n; i++) if (!vis[i]) q.emplace(i);
    for (int l = -1, r = 0; r < n; r++) {
        if (res[r] == -1) continue;
        if (l == -1) {l = r; continue;}
        int low = max(res[l], res[r]);
        // mdebug(l, r, low);
        for (int i = l + 1; i < r; i++) {
            assert(!q.empty());
            auto it = q.upper_bound(low);
            assert(it != q.end());
            res[i] = *it;
            q.erase(it);
        }
        l = r;
    }
    return res;
}

// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static -DSPN_LOCAL
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -DSPN_LOCAL
// TeamA$2026SX_Day2*AC~

/*
4 1
10
1 3 0 8 7 2 5 4 6 9

print(20, 1000)
for _ in range(1000):
    n = 100
    print(n)
    r = list(range(n))
    shuffle(r)
    print(' '.join(map(str, r)))
*/
