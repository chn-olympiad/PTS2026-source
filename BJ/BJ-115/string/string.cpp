#include <bits/stdc++.h>
using namespace std;
int C, T, n, k, dp[2005], fm[2005];
vector<int> itm;
string s, ans;
void output(int kk) {
    if(fm[kk] == -1) return;
    output(kk - itm[fm[kk] - 1]);
    ans += "1";
    for(int i = 1; i <= fm[kk]; i++) ans += "0";
}
void solve() {
    cin >> n >> k >> s;
    if(C <= 3) {
        for(int len = n; len <= 15; len++) {
            for(int i = 0; i < (1 << len); i++) {
                string t = "";
                for(int j = 0; j < len; j++) {
                    if((i >> j) & 1) t += '1';
                    else t += '0';
                }
                int flg = 0;
                for(int j = 0; j + n - 1 < len; j++) if(t.substr(j, n) == s) flg = 1;
                if(!flg) continue;
                int cnt = 0;
                for(int j = 0; j < len; j++) for(int k = j; k < len; k++) if(t.substr(j, k - j + 1) < s) cnt++;
                if(cnt == k) {
                    cout << t << "\n";
                    return;
                }
            }
        }
        cout << "Impossible\n";
        return;
    }
    if(C <= 6) {
        ans = "";
        memset(dp, 0x3f, sizeof dp);
        memset(fm, -1, sizeof fm);
        itm.clear();
        for(int len = 1; len < n; len++) {
            itm.push_back(len * (len + 1) / 2);
            if(itm.back() > k) break;
        }
        for(int len = n; len <= 2000; len++) {
            itm.push_back((2 * len - n) * (n - 1) / 2);
            if(itm.back() > k) break;
            dp[itm.back()] = len, fm[itm.back()] = len - 1;
        }
        //dp[0] = 0;
        for(int j = itm.size() - 1; j >= 0; j--) for(int i = 1; i <= k; i++) if(i >= itm[j] && dp[i - itm[j]] + j + 2 < dp[i]) dp[i] = dp[i - itm[j]] + j + 2, fm[i] = j + 1;
        if(dp[k] == 0x3f3f3f3f) {
            cout << "Impossible\n";
            return;
        }
        output(k);
        cout << ans.substr(1) << "\n";
        return;
    }
    cout << "Impossible\n";
}
signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> C >> T;
    while(T--) solve();
    return 0;
}

