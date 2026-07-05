#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 LL;

const int N = 2e5 + 10;
int cc, T, FF, ans;

ll n, m;
string st, res;
map<string, bool> mp;
void dfs(int x, string ret) {
    if(mp[ret] || x >= ans) return; mp[ret] = 1;
    string ret_ = ret;
    // cout << st << " " << x << " " << ret << "\n";
    ll sum = 0;
    for(int i = 0; i < x + n; i++) {
        for(int j = i, k = 1; j < n + x && k <= n; j++, k++) {
            if(ret[j] < st[k]) { sum += (n + x - j); break; }
            else if(ret[j] == st[k] && j - i + 1 < n) sum++;
            else break;
        }
        // cout << sum << "\n";
    }
    if(sum == m && x < ans) { res = ret_, FF = 1; ans = x; return; }
    dfs(x + 1, "0" + ret);
    dfs(x + 1, "1" + ret);
    dfs(x + 1, ret + "0");
    dfs(x + 1, ret + "1");
}

void solve() {
    mp.clear();
    cin >> n >> m >> st; res = st;
    st = "#" + st; FF = 0; ans = 16 - n;
    int m_ = m;
    m -= (n - 1);
    for(int i = 2; i <= n; i++) {
        bool flag = 0;
        for(int j = i, k = 1; j <= n; j++, k++) {
            if(flag) m--;
            else {
                if(st[j] < st[k]) m--, flag = 1;
                if(st[j] == st[k]) m--;
                if(st[j] > st[k]) break;
            }
        }
    }
    if(m < 0) { cout << "Impossible\n"; return; }
    if(m == 0) { cout << res << "\n"; return; }
    // cout << m << "\n";

    if(st.find('1') == -1) {
        if(n == 1 || m % (n - 1) != 0) res = "Impossible";
        else {
            for(int i = 1; i <= m / (n - 1); i++)
                res = res + "0";
        }
        cout << res << "\n"; return;
    }
    else if(cc <= 3) {
        m = m_;
        dfs(0, res);
        if(!FF) cout << "Impossible\n";
        else cout << res << "\n";
        return;
    }
    else if(st.find('0') == -1) {
        
    }
    cout << res << "\n";
}
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin.tie(0) -> sync_with_stdio(0);
    cin >> cc >> T;
    while(T--) solve();
    return 0;
}