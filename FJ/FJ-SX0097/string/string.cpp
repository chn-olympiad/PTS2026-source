#include <bits/stdc++.h>

using namespace std;

int c, T, n, k, ccc[5001];
string s, t;

bool bf(int p, int len) {
    bool fl = false;
    if (p >= len) {
        int f = 0, sum = 0;
        for (int i = 0; i < len - n + 1; i++)
            if (t.substr(i, n) == s)
                f = 1;
        for (int i = 0; i < len; i++)
            for (int j = i; j < len; j++)
                if (t.substr(i, j - i + 1) < s)
                    sum++;
        return f && sum == k;
    } t[p] = '0', fl = bf(p + 1, len);
    if (fl) return true;
    t[p] = '1', fl |= bf(p + 1, len);
    return fl;
}

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin.tie(0)->sync_with_stdio(false);
    for (int i = 1; i <= 5000; i++)
        ccc[i] = i * (i + 1) / 2;
    cin >> c >> T;
    while (T--) {
        cin >> n >> k >> s;
        int sum = n * (n + 1) / 2 - 1;
        if (sum > k)
            {cout << "Impossible\n"; continue ;}
        if (c >= 1 && c <= 3) {
            int f = 1; t.resize(n);
            for (int i = n; i <= 15; t.resize(i + 1), i++)
                if (bf(0, i)) {f = 0; cout << t << '\n'; break ;}
            if (f) cout << "Impossible\n";
        } if (c >= 4 && c <= 6 || c == 0) {
            if (n == 1)
                {cout << "Impossible\n"; continue ;}
            int cnt = (k - sum) / (n - 1);
            int ss = (k - sum) - cnt * (n - 1);
            while (ss) {
                int p = upper_bound(ccc + 1, ccc + 5001, ss) - ccc - 1;
                for (int i = 1; i <= p; i++)
                    cout << '0'; cout << '1';
                ss -= ccc[p];
            } for (int i = 1; i <= cnt; i++)
                cout << '0';
            cout << s << '\n';
        }
    } return 0;
}
