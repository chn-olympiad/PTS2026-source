//GZ-025 贵阳市华师一学校 孙宇宸
#include <bits/stdc++.h>
using namespace std;

using ui = unsigned;
using ull = unsigned long long;
using pii = pair<ui, ui>;

constexpr ui N = 5000 + 10, P = 998'244'353;

ui qPow(ui a, ui b) {
    ui res = 1;
    for ( ; b; b >>= 1) {
        if (b & 1) {
            res = (ull)res * a % P;
        }
        a = (ull)a * a % P;
    }
    return res;
}

ui inv[N], a[N], pick[N], sz[N];
vector<ui> adj[N];
unordered_map<ui, ui> prob[N];

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    vector<int> b(n);
    for (int i = 0; i < m; ++i) {
        cin >> b[i];
    }
    vector<int> op;
    auto dfs = [&](auto &&self, const vector<int> &v) {
        if (v.size() < b.size()) {
            return false;
        }
        if (v.size() == b.size()) {
            if (v == b) {
                return true;
            }
            return false;
        }
        vector<int> nv = v;
        int x = v[0] ^ v[1];
        nv.erase(v.begin());
        nv.erase(v.begin());
        nv.push_back(x);
        op.push_back(1);
        if (self(self, nv)) {
            return true;
        }
        op.pop_back();

        nv = v;
        x = v[v.size() - 1] ^ v[v.size() - 2];
        nv.pop_back();
        nv.pop_back();
        nv.insert(nv.begin(), x);
        op.push_back(2);
        if (self(self, nv)) {
            return true;
        }
        op.pop_back();
    };
    if (dfs(dfs, a)) {
        cout << "Yes\n";
        for (int i : op) {
            cout << i << ' ';
        }
        cout << '\n';
    } else {
        cout << "No\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    int c, t;
    cin >> c >> t;
    while (t--) {
        solve();
    }
    return 0;
}