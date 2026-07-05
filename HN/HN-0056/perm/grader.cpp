#include <bits/stdc++.h>
#include "perm.h"

using namespace std;
namespace grader {
    int n, m;
    vector<int> p;
    int ask(vector<int> w) {
        vector<int> s(n);
        for (int x: w) s[x] = 1;
        for (int i = 0; i < n; i++)
            if (!s[i])
                return i;
        return n;
    }
    int query(int l, int r) {
        if (l < 0 or r > n - 1 or l > r) {
            cout << "Invalid operation." << endl;
            exit(0);
        }
        m++;
        // cout << l << ' ' << r << endl;
        // cout << ask(vector<int>(p.begin() + l, p.begin() + r + 1)) << endl;
        return ask(vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}
int query (int l, int r) {
    return grader::query(l, r);
}

signed main() {
    freopen ("perm.in", "r", stdin);
    int c, t, m = 0;
    cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n;
        cin >> n;
        vector<int> p(n);
        for (int j = 0; j < n; j++) cin >> p[j];
        grader::n = n;
        grader::m = 0;
        grader::p = p;
        auto q = perm(n);
        if (static_cast<int>(q.size()) != n) {
            cout << "Invalid operation." << endl;
            return 0;
        }
        vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                cout << "Wrong answer." << endl;
                return 0;
            }
            f[q[j]] = 1;
        }
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    cout << "Wrong answer." << endl;
                    return 0;
                }
            }
        m = max(m, grader::m);
    }
    cout << "Correct.\n" << m << endl;
    return 0;
}
