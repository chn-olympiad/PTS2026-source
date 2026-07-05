#include<bits/stdc++.h>
using namespace std;
int n, k; string s;
string ans; bool ok;
bool chk(string a, string b) {
    int len = a.length(), m = b.length();
    for(int i = 0; i + m <= len; i++) {
        if(a.substr(i, m) == b) return 1;
    }
    return 0;
}
void dfs(int l, int sum) {
    // cout << l << ' ' << ans << ' ' << sum << '\n';
    if(ok || l > 15 || sum > k) return ;
    if(sum == k && chk(ans, s)) {
        ok = 1;
        cout << ans << '\n';
        return ;
    }
    int cnt = 0;
    ans[l] = '0';
    for(int i = 0; i <= l; i++) {
        int p, j; bool flag = 0;
        for(p = 0, j = i; j <= l && p < n; j++, p++) {
            if(ans[j] < s[p]) {
                cnt++; flag = 1;
                break;
            }
            if(ans[j] > s[p]) {flag = 1; break;}
        }
        if(!flag && n > l - i + 1) cnt++;
    }
    dfs(l + 1, sum + cnt);
    ans[l] = '1'; cnt = 0;
    for(int i = 0; i <= l; i++) {
        int p, j; bool flag = 0;
        for(p = 0, j = i; j <= l && p < n; j++, p++) {
            if(ans[j] < s[p]) {
                cnt++; flag = 1;
                break;
            }
            if(ans[j] > s[p]) {flag = 1; break;}
        }
        if(!flag && n > l - i + 1) cnt++;
    }
    dfs(l + 1, sum + cnt);
    ans[l] = 0; cnt = 0;
}
int main() {
    ios::sync_with_stdio(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, t; cin >> c >> t;
    while(t--) {
        cin >> n >> k;
        cin >> s;
        ans.clear(); ans.resize(n + 5);
        ok = 0; dfs(0, 0);
        if(!ok) cout << "Impossible\n";
    }
    return 0;
}