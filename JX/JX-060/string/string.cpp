#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5e3 + 10;
int c, t, n, k;
string ans, s;
vector<string> g;
bool check(string t) {
    g.clear();
    int len = t.size();
    for(int i = 0; i < t.size(); i++) {
        string tmp = "";
        for(int j = i; j < t.size(); j++) {    
            tmp = tmp + t[j];
            g.push_back(tmp);
        }
    }
    if(k > g.size()) return false;
    sort(g.begin(), g.end());
    if(s <= g[0] && k == 0) return true;
    else if(s <= g[0]) return false;
    if(g[k - 1] < s && s <= g[k]) return true;
    return false;
}
bool dfs(string t, int pos, int len) {
    if(pos == len) {
        if(check(t)) {
            ans = t;
            return true;
        }
        return false;
    }
    if(dfs(t + '0', pos + 1, len)) return true;
    if(dfs(t + '1', pos + 1, len)) return true;
    return false;
}
void work() {
    ans = "QAQ";
    g.clear();
    cin >> n >> k;
    cin >> s;
    if(k == 0) {
        cout << s << "\n";
        return ;
    }
    for(int i = 2; i <= 15; i++) if(dfs("", 0, i)) { cout << ans << "\n"; return ;}
    cout << "Impossible" << "\n";
    return ;
}
signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin >> c >> t;
    while(t--) work();
    return 0;
}