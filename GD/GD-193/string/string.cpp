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
            for(int l = 0; l < len; l++) {
                bool flg = true;
                for(int r = l; r < len; r++) {
                    string subt = t.substr(l, r - l + 1);
                    if(subt < s) res++;
                }
            }
            return res;
        };
        for(int len = 1; len <= 15; len++) {
            for(int T = 0; T < (1 << len); T++) {
                string t;
                for(int i = 0; i < len; i++) t += ('0' + ((T >> i) & 1));
                if(f(len, t) == k) { cout << t << "\n"; return; }
            }
        }
        cout << "Impossible\n";
    }
}

void solution() {
    int n, k; cin >> n >> k;
    string s; cin >> s;
    if(subA::check(n)) { subA::solve(n, k, s); }
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    fileIO("string");
    int test_num = 1; cin >> test_id >> test_num;
    for(; test_case <= test_num; test_case++) solution();
    return 0;
}