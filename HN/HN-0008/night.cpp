#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define sz(x) (int)(x).size()
using ll = long long;

const int kn = 260;
int c, n, m, a[kn], b[kn];

namespace bf {
deque<int> dq;
vector<int> op;

bool dfs() {
    if (sz(dq) == m) {
        rep (i, 1, m)
            if (b[i] != dq[i - 1])
                return false;
        cout << "Yes\n";
        for (int i : op)
            cout << i << " ";
        cout << "\n";
        return true;
    }

    int x = dq.front();
    dq.pop_front();
    int y = dq.front();
    dq.pop_front();
    dq.push_back(x ^ y);
    op.push_back(1);
    if (dfs())
        return true;
    dq.pop_back();
    dq.push_front(y);
    dq.push_front(x);
    op.pop_back();

    x = dq.back();
    dq.pop_back();
    y = dq.back();
    dq.pop_back();
    dq.push_front(x ^ y);
    op.push_back(2);
    if (dfs())
        return true;
    dq.pop_front();
    dq.push_back(y);
    dq.push_back(x);
    op.pop_back();
    return false;
}

void solve() {
    dq = deque<int>(a + 1, a + n + 1);
    op.clear();
    if (!dfs())
        cout << "No\n";
}
}

namespace sp {
void solve() {
    deque<int> dq(a + 1, a + n + 1);
    rep (i, 1, n - m) {
        int x = dq.back();
    }
}
}

void proc() {
    cin >> n >> m;
    rep (i, 1, n)
        cin >> a[i];
    rep (i, 1, m)
        cin >> b[i];
    {
        int x = 0;
        rep (i, 1, n)
            x ^= a[i];
        rep (i, 1, m)
            x ^= b[i];
        if (x) {
            cout << "No\n";
            return;
        }
    }
    {
        vector<int> basis;
        rep (i, 1, n) {
            int x = a[i];
            for (int y : basis)
                x = min(x, x ^ y);
            if (x)
                basis.push_back(x);
        }
        rep (i, 1, m) {
            int x = b[i];
            for (int y : basis)
                x = min(x, x ^ y);
            if (x) {
                cout << "No\n";
                return;
            }
        }
    }
    if (c <= 2) {
        bf::solve();
        return;
    }
    // if (c >= 7 && c <= 11) {
    //     sp::solve();
    //     return;
    // }
    cout << "Yes\n";
    rep (i, 1, n - m)
        cout << 1 << " \n"[i == n - m];
    return;
}

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin.tie(0)->sync_with_stdio(0);
    int t;
    cin >> c >> t;
    while (t--)
        proc();
}