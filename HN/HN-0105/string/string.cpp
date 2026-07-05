#include <bits/stdc++.h>
using namespace std;
int n, k;
string s, t, res;
void dfs(int len) {
    if (len > 15)
        return ;
    if (res != "" && res.size() < len)
        return ;
    if (len >= n) {
        int pos = t.find(s);
        if (pos != -1) {
            int now = 0;
            for (int i = 0; i < t.size(); i++) {
                for (int j = i; j < t.size(); j++) {
                    if (j - i >= s.size())
                        break;
                    if (t[j] < s[j - i]) {
                        now += t.size() - j;
                        break;
                    }
                    else if (t[j] > s[j - i])
                        break;
                    if (j - i + 1 != s.size())
                        now++;
                }
            }
            if (now == k && (len < res.size() || res == "")) {
                res = t;
                return ;    
            }
        }
    }
    t += "0";
    dfs(len + 1);
    t.pop_back();
    t += "1";
    dfs(len + 1);
    t.pop_back();
}
int tid;
void solve() {
    cin >> n >> k >> s;
    res = "";
    dfs(0);
    if (res == "")
        cout << "Impossible\n";
    else
        cout << res << '\n';
}
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios :: sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> tid >> T;
    while (T--)
        solve();
    return 0;
}