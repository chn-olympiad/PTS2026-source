#include <bits/stdc++.h>

using namespace std;

const int N = 5e3 + 10, mod = 998244353;

int c, t, n, k, ans;
int f[N];
pair<int, int> from[N];
string s, anss;

bool check (string a, string b) {
    int flag = 0;
    for (int i = 0; i + a.size() <= b.size(); i++) {
        flag = 0;
        for (int j = 0; j < a.size(); j++) {
            if (a[j] != b[i + j]) {
                flag = 1;
                break;
            }
        }
        if (!flag)
            return 1;
    }
    return 0;
}

void dfs (int x, string s1) {
    if (x == 15)
        return ;
    if (x >= n) {
        if (check(s, s1)) {
            int cnt = 0;
            for (int i = 0; i < x; i++)
                for (int j = i; j < x; j++) {
                    string tmp = "";
                    for (int k = i; k <= j; k++)
                        tmp += s1[k];
                    cnt += (tmp < s);
                }
            if (cnt == k) {
                if (ans > k)
                    ans = k, anss = s1;
                return ;
            }
        }
    }
    dfs(x + 1, s1 + '0');
    dfs(x + 1, s1 + '1');
}

void dfs1 (int x) {
    if (x == 0)
        return ;
    dfs1(from[x].first);
    cout << "1";
    for (int i = 1; i <= from[x].second; i++)
        cout << "0";
}

int main (void) {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    freopen ("string.in", "r", stdin);
    freopen ("string.out", "w", stdout);
    cin >> c >> t;
    if (c >= 4 && c <= 6) {
        memset(f, 0x3f, sizeof f);
        f[0] = 0;
        for (int i = 1; i <= 200; i++)
            for (int j = 1; j * (j + 1) / 2 <= i; j++)
                if (f[i] > f[i - j * (j + 1) / 2] + 1)
                    f[i] = min(f[i], f[i - j * (j + 1) / 2] + 1),
                    from[i] = {i, j};
    }
    while (t--) {
        cin >> n >> k >> s;
        ans = 1e9;
        anss = "Impossible";
        if (c >= 4 && c <= 6) {
            int num = n * (n + 1) / 2 - 1;
            k -= num;
            if (k < 0) {
                cout << "Impossible\n";
                continue;
            }
            cout << s;
            for (int i = 1; i <= k / (n - 1); i++)
                cout << "0";
            dfs1(k - (k / (n - 1) * (n - 1)));
            cout << '\n';
            continue;
        }
        dfs(0, "");
        cout << anss << '\n';
    }
    return 0;
}
//g++ ./string.cpp -o ./a