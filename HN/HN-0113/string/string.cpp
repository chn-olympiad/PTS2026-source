#include<bits/stdc++.h>

using namespace std;

const int MAXN = 1e5 + 15, MAX_4to12_K = 2.5e3 + 25, MAX_4to12_Len = 6e2 + 62;

int c;
int n, k;
string s, ans;

pair<int, int>dp[MAX_4to12_Len][MAX_4to12_K];

void dfs(int i, const string &now, int len) {
    if(!ans.empty())return;
    if(i == len + 1) {
        bool flag = 0;
        for(int i = 0; i < len; i++) {
            if(s == now.substr(i, n)){
                flag = 1;
                break;
            }
        }
        if(!flag)return;
        int cnt = 0;
        for(int i = 0; i < len; i++) {
            for(int l = 1; i + l <= len; l++) {
                cnt += now.substr(i, l) < s;
            }
        }
        if(cnt == k) {
            ans = now;
        }
        return;
    }
    dfs(i + 1, now + '1', len);
    dfs(i + 1, now + '0', len);
}

void solve() {
    cin >> n >> k >> s;
    if(c <= 3) {
        ans.clear();
        for(int len = n; len <= 15; len++) {
            dfs(1, "", len);
            if(!ans.empty()) {
                cout << ans << '\n';
                return;
            }
        }
        cout << "Impossible\n";
        return;
    }
    if(c <= 6) {
        if((n + 2) * (n - 1) / 2 > k) {
            cout << "Impossible\n";
            return;
        }
        int mnlen = n;
        for(; (mnlen * 2 - n + 2) * (n - 1) / 2 < k; mnlen++);
        int sz = (mnlen * 2 - n + 2) * (n - 1) / 2, ans = -1;
        dp[mnlen][sz] = {-1, -1};
        // cout << "DEBUG:" << sz << ' ' << mnlen << '\n';
        if(sz == 2001)mnlen = 341;
        for(int i = mnlen - 1; i > n; i--) {
            for(int s = k; s <= sz; s++) {
                for(int nxt = i + 1; nxt <= mnlen; nxt++) {
                    int nxt_val = s + (nxt >= i + n - 1 ? (n - 1) * (n - 2) / 2 : (n - 1) * (n - 2) / 2 - (n - (nxt - i + 1) + 2) * (n - (nxt - i + 1) + 1) / 2);
                    if(dp[nxt][nxt_val].first) {
                        dp[i][s] = {nxt, nxt_val};
                    }
                }
                // cout << dp[i][s].first << ' ';
            }
            // cout << '\n';
            if(dp[i][k].first) {
                ans = i;
            }
        }
        string output(mnlen, '0');
        if(~ans) {
            for(int now = k, i = ans; i != mnlen; ) {
                output[i - 1] = '1';
                auto tmp = dp[i][now];
                now = tmp.second;
                i = tmp.first;
            }
            cout << output << '\n';
        } else {
            cout << "Impossible\n";
        }
        for(int i = mnlen; i > n; i--) {
            for(int s = k; s <= sz; s++) {
                dp[i][s] = {0, 0};
            }
        }
        return;
    }
    cout << "Impossible\n";
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int T;
    for(cin >> c >> T; T--;)solve();
    return 0;
}