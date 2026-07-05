#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 250 + 10;

int c, t;

int n, m;

int a[N * 2], b[N];

int flg;
vector < int > op;

void dfs (deque < int > a, int n) {
    if (n == m) {
        for (int i = 1 ; i <= n ; i ++) {
            int v = a.front (); a.pop_front ();
            if (v != b[i]) return;
        }
        
        cout << "Yes\n";
        for (auto v : op) cout << v << ' ';
        cout << '\n';

        flg = 1;
        return;
    }

    int a1 = a.front (); a.pop_front ();
    int a2 = a.front (); a.pop_front ();

    a.push_back (a1 ^ a2); op.push_back (1);

    dfs (a, n - 1); a.pop_back(); op.pop_back ();

    if (flg) return;

    int an  = a.back (); a.pop_back ();
    int ann = a.back (); a.pop_back ();

    a.push_front (a2);
    a.push_front (a1);

    a.push_front (an ^ ann); op.push_back (2);
    
    dfs (a, n - 1); a.pop_front(); op.pop_back ();

    a.push_back (ann);
    a.push_back (an);
}

void BF () {
    flg = 0; op.clear();

    deque < int > st;
    
    for (int i = 1 ; i <= n ; i ++) st.push_back (a[i]);

    dfs (st, n);

    if (! flg) cout << "No\n";
}

void me1 () {
    int xr = 0;
    for (int i = 1 ; i <= n ; i ++) xr ^= a[i];
    if (xr == b[1]) {
        cout << "Yes\n";
        for (int i = 1 ; i < n ; i ++) cout << 1 << '\n';
        return;
    }

    cout << "No\n";
}

void solve () {
    cin >> n >> m;

    for (int i = 1 ; i <= n ; i ++) cin >> a[i];
    for (int i = 1 ; i <= m ; i ++) cin >> b[i];

    if (c <= 2) BF();
    if (c == 3) me1 ();
}

signed main () {
    ios :: sync_with_stdio (false);
    cin.tie (0), cout.tie (0);

    freopen ("night.in", "r", stdin);
    freopen ("night.out", "w", stdout);

    cin >> c >> t;
    while (t --) solve ();
}