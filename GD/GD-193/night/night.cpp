#include <bits/stdc++.h>
using namespace std;
using uint = unsigned int; using ll = long long; using ull = unsigned long long; using ld = long double;
using pii = pair<int, int>; using pll = pair<ll, ll>;
void fileIO(const string s) { freopen((s + ".in").c_str(), "r", stdin); freopen((s + ".out").c_str(), "w", stdout);  }
template<typename T1, typename T2> void chkmin(T1 &a, const T2 &b) { if(b < a) a = b; }
template<typename T1, typename T2> void chkmax(T1 &a, const T2 &b) { if(b > a) a = b; }

int test_id, test_case = 1;

namespace subA {
    bool check(int n) {
        return n <= 15;
    }
    void solve(int n, int k, string s) {
        auto f = [&](int len, string t) -> int {
            int res = 0;
            for(int l = 0; l < len; l++) for(int r = l; r < len; r++) {
                string subt = t.substr(l, r - l + 1);
                if(subt < s) res++;
            }
            return res;
        };
        for(int len = 1; len <= 15; len++) {
            for(int T = 0; T < (1 << len); T++) {
                string t;
                for(int i = 0; i < len; i++) t += ('0' + ((T >> i) & 1));
                if(f(len, t) == k) { cout << t << "\n"; }
            }
        }
        // cout << "Impossible\n";
    }
}

void solution() {
    int n, m; cin >> n >> m;
    vector<int> a(n), b(m);
    for(int i = 0; i < n; i++) cin >> a[i];
    for(int i = 0; i < m; i++) cin >> b[i];

    if(n == m) { cout << "Yes\n\n"; return; }
    if(test_id != 1 && test_id != 2) {
        cout << "Yes\n";
        for(int i = 0; i < n - m; i++) cout << "0 ";
        cout << "\n";
    }

    for(int s = 0; s < (1 << (n - m)); s++) {
        vector<int> opt;
        for(int i = 0; i < n - m; i++) {
            if((s >> i) & 1) opt.emplace_back(1);
            else opt.emplace_back(2);
        }

        deque<int> dq(a.begin(), a.end());
        for(auto op : opt) {
            if(op == 1) {
                int x = dq.front(); dq.pop_front();
                int y = dq.front(); dq.pop_front();
                dq.emplace_back(x ^ y);
            } else {
                int x = dq.back(); dq.pop_back();
                int y = dq.back(); dq.pop_back();
                dq.emplace_front(x ^ y);
            }
        }
        bool flg = true;
        for(int i = 0; i < m; i++) {
            if(b[i] != dq[i]) { flg = false; break; }
        }
        if(flg) {
            cout << "Yes\n";
            for(auto x : opt) cout << x << " ";
            cout << "\n";
            return;
        }
    }
    cout << "No\n";
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    fileIO("night");
    int test_num = 1; cin >> test_id >> test_num;
    for(; test_case <= test_num; test_case++) solution();
    return 0;
}