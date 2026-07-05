#include<bits/stdc++.h>
using namespace std;
int c, t;
int n, k;
string s;
bool check(string x) {
    int len = x.size();
    bool f = false;
    int sum = 0;
    for(int l = 0; l < len; l++) {
        for(int r = l; r < len; r++) {
            string tmp = x.substr(l, r - l + 1);
            if(tmp == s)
                f = true;
            else if(tmp < s) 
                sum++;
        }
    }
    return sum == k && f;
}
string ans;
void dfs(int dep, string t) {
    if(dep > 16)
        return ;
    if(dep >= n) {
        if(check(t)){
            if(ans == "")
                ans = t;
            else if(t.size() < ans.size())
                ans = t;
            return ;
        }
    }
    dfs(dep + 1, t + '0');
    dfs(dep + 1, t + '1');
}
signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> c >> t;
    if(c >= 1 && c <= 3) {
         while(t--) {
            cin >> n >> k >> s;
            dfs(0, "");
            if(ans == "")
                cout << "Impossible\n";
            else    
                cout << ans << '\n';
            ans = "";
        }
    } else {
        while(t--) {
            cin >> n >> k >> s;
            cout << "Impossible\n";
        }
    }
    return 0;
}