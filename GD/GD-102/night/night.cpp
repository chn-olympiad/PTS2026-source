#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using ui = unsigned int;
using ull = unsigned long long;
using pii = pair<int, int>;
const int N = 255;

template<typename T> void chk_min(T &x, const T &y) { x = x < y ? x : y; }
template<typename T> void chk_max(T &x, const T &y) { x = x < y ? y : x; }
template<typename T> T lowbit(T x) { return x & -x; }

int tid, tc;
int n, m, a[N], b[N];

namespace BF1 {
    void solve() {
        for (int s = 0; s < 1 << n - m; ++s) {
            deque<int> q;
            for (int i = 1; i <= n; ++i) q.push_back(a[i]);
            for (int i = 0; i < n - m; ++i) {
                if (~s >> i & 1)  {
                    int x = q.front(); q.pop_front();
                    int y = q.front(); q.pop_front();
                    q.push_back(x ^ y);
                } else {
                    int x = q.back(); q.pop_back();
                    int y = q.back(); q.pop_back();
                    q.push_front(x ^ y);
                }
            }
            bool ok = 1;
            for (int i = 1; i <= m; ++i) ok &= q.front() == b[i], q.pop_front();
            if (ok) {
                cout << "Yes\n";
                for (int i = 0; i < n - m; ++i) cout << (s >> i & 1) + 1 << ' ';
                cout << '\n';
                return;
            }
        }
        cout << "No\n";
    }
}

namespace BF2 {
    void solve() {
        int sum = 0;
        for (int i = 1; i <= n; ++i) sum ^= a[i];
        if (sum == b[1]) {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; ++i) cout << "1 ";
            cout << '\n';
        } else cout << "No\n";
    }
}

namespace BF3 {
    void solve() {
        deque<int> q;
        for (int i = 1; i <= n; ++i) q.push_back(a[i]);
        for (int i = 1; i <= n - m; ++i) {
            int x = q.back(); q.pop_back();
            int y = q.back(); q.pop_back();
            q.push_front(x ^ y);
        }
        bool ok = 1;
        for (int i = 1; i <= m; ++i) ok &= q.front() == b[i], q.pop_front();
        if (ok) {
            cout << "Yes\n";
            for (int i = 0; i < n - m; ++i) cout << "2 ";
            cout << '\n';
        } else cout << "No\n";
    }
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("night.in", "r", stdin), freopen("night.out", "w", stdout);
    cin >> tid >> tc;
    while (tc--) {
        cin >> n >> m;
        for (int i = 1; i <= n; ++i) cin >> a[i];
        for (int i = 1; i <= m; ++i) cin >> b[i];
        if (tid <= 2) BF1::solve();
        else if (tid == 3) BF2::solve();
        else BF3::solve();
    }
    return 0;
}