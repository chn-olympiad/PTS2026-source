// For n <= 15 (A) and special B - 30pts.

#include <bits/stdc++.h>
using namespace std;

constexpr int N = 205;

int c, test, n, k;
string s;

void brute() {
    for (int l = n; l <= 15; ++l) for (int S = 0; S < (1 << l); ++S) {
        string t = "";
        for (int i = 0; i < l; ++i) t += (S >> i & 1) ? "1" : "0";
        
        bool fl = false;
        for (int i = 0; i + n - 1 < l; ++i) if (t.substr(i, n) == s) fl = true;
        if (!fl) continue;

        int num = 0;
        for (int L = 0; L < l; ++L) for (int R = L; R < l; ++R) if (t.substr(L, R - L + 1) < s) ++num;
        if (num != k) continue;

        cout << t << '\n';
        return void();
    }

    cout << "Impossible" << '\n';
    return void();
}

inline vector <int> spB() {
    vector <int> ans(0u);

    if (n == 1) return ans;

    // n > 1

    int num = n * (n + 1) / 2 - 1;
    if (num > k) return ans;

    int len = n;

    while (num <= k) ++len, num += n - 1;
    --len, num -= n - 1;

    if (num == k) return ans;

    k -= num;

    if (n == 2) return ans.emplace_back(k), ans;

    for (int len = 50; len; --len) {
        if (!k) return ans;

        static int L;
        if (len < n) L = len * (len + 1) / 2;
        else L = (len - n + 1) * (n - 1) + (n - 2) * (n - 1) / 2;

        while (k >= L) k -= L, ans.emplace_back(len);
    }

    return ans;
}

int main() {
    FILE *FIN = freopen("string.in", "r", stdin), *FOUT = freopen("string.out", "w", stdout);

    cin.tie(0) -> sync_with_stdio(false);

    cin >> c >> test;

    while (test--) {
        cin >> n >> k;
        cin >> s;

        if (n <= 15) {
            brute();
            continue;
        }

        vector <int> ans = spB();

        auto ed = ans.begin();
        while (ed != ans.end()) ++ed;
        --ed;

        for (auto it = ans.begin(); it != ans.end(); ++it) {
            int l = *it;
            for (int i = 1; i <= l; ++i) cout << '0';
            if (it != ed) cout << '1';
        }
        cout << '\n';
    }

    return 0;
}