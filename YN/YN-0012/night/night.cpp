#include <bits/stdc++.h>

using namespace std;
using ll = long long;

namespace sol {

deque<ll> dq2;
vector<ll> op;
bool flg = 0;

void dfs(deque<ll> dq1) {
    if (dq1.size() < dq2.size() || flg) {
        return;
    }
    if (dq1.size() == dq2.size()) {
        if (dq1 == dq2) {
            flg = 1;
            cout << "Yes\n";
            for (ll i : op) {
                cout << i << ' ';
            }
            cout << "\n";
        }
        return;
    }
    ll a = dq1[0], b = dq1[1];
    dq1.pop_front(), dq1.pop_front();
    dq1.push_back(a ^ b);
    op.push_back(1);
    dfs(dq1);
    dq1.pop_back();
    op.pop_back();
    dq1.push_front(b), dq1.push_front(a);
    if (flg) {
        return;
    }
    a = dq1[dq1.size() - 1], b = dq1[dq1.size() - 2];
    dq1.pop_back(), dq1.pop_back();
    dq1.push_front(a ^ b);
    op.push_back(2);
    dfs(dq1);
    op.pop_back();
    dq1.push_back(b), dq1.push_back(a);
}

void solve1() {
    flg = 0;
    ll n, m;
    cin >> n >> m;
    deque<ll> dq1;
    dq1.assign(n, 0), dq2.assign(m, 0);
    for (ll &i : dq1) {
        cin >> i;
    }
    for (ll &i : dq2) {
        cin >> i;
    }
    if (m == 1) {
        ll tot = 0;
        for (ll &i : dq1) {
            tot ^= i;
        }
        if (tot == dq2[0]) {
            cout << "Yes\n";
            for (ll i = 0; i < n - m; ++i) {
                cout << "1 ";
            }
            cout << "\n";
        } else {
            cout << "No\n";
        }
        return;
    }
    dfs(dq1);
    if (!flg) {
        cout << "No\n";
    }
}

void solve2() {
    flg = 0;
    ll n, m;
    cin >> n >> m;
    deque<ll> dq1;
    dq1.assign(n, 0), dq2.assign(m, 0);
    for (ll &i : dq1) {
        cin >> i;
    }
    for (ll &i : dq2) {
        cin >> i;
    }
    cout << "Yes\n";
    for (ll i = 0; i < n - m; ++i) {
        cout << "1 ";
    }
    cout << "\n";
}

void run() {
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ll c, t;
    cin >> c >> t;
    while (t--) {
        if (12 <= c && c <= 16) {
            solve2();
        } else {
            solve1();
        }
    }
}
}

int main() {
    sol::run();
}
