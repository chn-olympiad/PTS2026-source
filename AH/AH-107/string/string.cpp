#include <bits/stdc++.h>
using namespace std;
#define int long long
int tt, c, n, k;
string s;
int len;
int dt;
int rtt;
int dt2;
int ls;
const int N = 2005;
int stri[N];
int ll;
int num[N];
void check(int x) {
    int d = k - (x + (x - len + 2)) * (len - 1) / 2;
    if(d < 0) {
        rtt = -2;
        return ;
    }
    int res = 0;
    //cout << d << endl;
    ll = rtt = 0;
    int st = lower_bound(num + 1, num + ls + 1, d) - num;
    for (int i = st; i > 0; i --) {
        while (d >= num[i]) {
            d -= num[i];
            stri[++ ll] = i;
            rtt += (i + 1);
        }
        if(d <= 0) break ;
    }
    if(d) rtt = -1;
}
string R = "";
bool check2(string x) {
    if(len > x.size()) return 0;
    for (int i = 0; i <= x.size() - len; i ++) {
        int flag = 0;
        for (int j = i; j < i + len; j ++) {
            if(s[j - i] != x[j]) {
                flag = 1;
                break;
            }
        }
        if(!flag) return 1;
    }
    return 0;
}
string my;
void dfs(int now) {
    if(now <= 15) {
        my += '0';
        dfs(now + 1);
        my.back() = '1';
        dfs(now + 1);
        my.pop_back();
    }
    if(now - 1 < n) return ;
    int cnt = 0;
    //cout << my << endl;
    for (int l = 1; l < now; l ++) {
        for (int r = l; r < now; r ++) {
            int flag = 0;
            for (int pos = l; pos <= min(r, l + n - 1); pos ++) {
                if(my[pos - 1] != s[pos - l]) {
                    if(my[pos - 1] < s[pos - l]) flag = 1;
                    else flag = -1;
                    break ;
                }
            }
            if(flag == 0) flag = (r - l + 1) < len;
            cnt += (flag > 0);
        }
    }

    if(cnt == k) {
        if((R == "" || R.size() > my.size() || (R.size() == my.size() && R > my)) && check2(my)) {
            R = my;
        }
    }
}
signed main(void) {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios :: sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> c >> tt;
    while (tt --) {
        cin >> n >> k;
        cin >> s;
        len = n;
        dt = 0;
        R = "";
        if(c >= 1 && c <= 3) {
            dfs(1);
            if(R == "") {
                cout << "Impossible\n";
                continue ;
            }
            cout << R << endl;
        }
        else if(c >= 4 && c <= 6) {
            for (int i = 1; i <= k; i ++) {
                dt += min(i, len - 1);
                num[i] = dt;
                ls = i;
                if(dt > k) break ;
            }
            if(len * (len + 1) / 2 >= k) {
                cout << "Impossible\n";
                continue ;
            }
            int l = len, r = k, ansl = -1, minl = 100000000;
            for (int i = l; i <= r; i ++) {
                check(i);
                if(rtt == -2) break ;
                if(rtt == -1) continue ;
                if(minl > i + rtt) {
                    minl = i + rtt;
                    ansl = i;
                }
            }
            if(ansl == -1) {
                cout << "Impossible\n";
                continue ;
            }
            for (int i = 1; i <= ansl; i ++) cout << 0;
            check(ansl);
            for (int i = 1; i <= ll; i ++) {
                cout << 1;
                while (stri[i] --) cout << 0;
            }
            cout << endl;
        }
    }
    return 0;
}
