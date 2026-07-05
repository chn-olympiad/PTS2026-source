// 15pts
#include<bits/stdc++.h>
using namespace std;

const int kMaxN = 2e5 + 5;

int C, T, n, k, f[kMaxN];
string s, res;

void dfs(string t) {
    if(t.size() > 15 || res.size()) return;
    if(t.size() >= n) {
        vector<string> v;
        int f = 0;
        for(int i = 0; i < t.size(); i++) {
            for(int j = i; j < t.size(); j++) {
                string tmp = t.substr(i, j - i + 1);
                f |= (tmp == s);
                v.emplace_back(tmp);
            }
        }
        if(f) {
            sort(v.begin(), v.end());
            int now = 0, cnt = 0;
            for(int i = 0; i < v.size() && now <= k; i++) {
                if(i && v[i] == v[i - 1]) {
                    ++cnt;
                    continue;
                }
                now += cnt, cnt = 1;
                if(now == k && v[i] == s) {
                    res = t;
                    return;
                }
            }
        }
    }
    dfs(t + '0');
    dfs(t + '1');
}

void solve() {
    cin >> n >> k >> s;
    if(C <= 3) {
        res = "";
        dfs("");
        cout << (res == "" ? "Impossible" : res) << '\n';
    } else if(C <= 6) {
        k -= (n + 2) * (n - 1) / 2;
        if(k < 0) return cout << "Impossible\n", void();
        if(k % (n - 1) == 0) {
            for(int i = 1; i <= k / (n - 1) + n; i++) {
                cout << "0";
            }
        } else {
            fill(f + 1, f + k + 1, 1e9);
            for(int i = 1; i < n; i++) {
                int x = i * (i + 1) / 2;
                for(int j = k; j >= x; j--) {
                    f[j] = min(f[j], f[j - x] + 1 + i);
                }
            }
            int sum = k % (n - 1), mn = 1e9, res = 0, res2 = 0;
            for(int i = 0; i <= k / (n - 1); i++, sum += n - 1) {
                if(f[sum] + k / (n - 1) + n - i < mn) {
                    mn = f[sum] + k / (n - 1) + n - i, res = i, res2 = sum;
                }
            }
            for(int i = 1; i <= k / (n - 1) + n - res; i++) cout <<"0";
            for(int i = res2; i; ) {
                int fl = 0;
                for(int j = 1; j * (j + 1) / 2 <= i && j < n; j++) {
                    if(f[i - j * (j + 1) / 2] + j + 1 == f[i]) {
                        i = i - j * (j + 1) / 2;
                        cout << "1";
                        for(int k = 1; k <= j; k++) cout <<"0";
                        fl = 1;
                        break;
                    }
                }
                if(!fl) break;
            }
        }
        cout << '\n';
    } else {
        cout << "Impossible\n";
    }
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    for(cin >> C >> T; T; T--) solve();
    return 0;
}
