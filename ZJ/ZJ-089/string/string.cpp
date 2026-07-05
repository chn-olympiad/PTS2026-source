#include <bits/stdc++.h>
#define int long long
#define F(i, a, b) for (int i = (a); i <= (b); ++i)
#define D(i, a, b) for (int i = (a); i >= (b); --i)
#define sz(x) ((int)x.size())
#define dout cerr
#define pii pair<int,int>
#define MLE cerr<<1.0*fabs(&Med-&Mbe)/1048576.0<<"MB\n";
#define FIO ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
bool Mbe;
using namespace std;
int ID;
int n, k;
string s, _s;
bool check(string t) {
    t = " " + t;
    int len = sz(t) - 1;
    bool flag = 0;
    F(l, 1, len-n+1) {
        if (t.substr(l, n) == _s) flag = 1;
    }
    if (!flag) return 0;
    int ans = 0;
    F(l, 1, len) {
        string o = " ";
        F(r, l, len) {
            o.push_back(t[r]);
            if (r-l+1 <= n) {
                if (o[r-l+1] != s[r-l+1]) {
                    if (o[r-l+1] < s[r-l+1]) ans += (len-r+1);
                    break;
                } else {
                    if (r-l+1 < n) ++ans;
                }
            } else {
                break;
            }
        }
    }
    return ans == k;
}
string cvt(int x, int o) {
    string res = "";
    bool flag = 0;
    D(i, o-1, 0) {
        if (x >> i & 1) res.push_back('1');
        else res.push_back('0');
    }
    return res;
}
void sol() {
    cin >> n >> k >> s;
    _s = s;
    s = " " + s;

    if (ID >= 4 && ID <= 6) {
        int cur = n * (n+1) / 2 - 1;
        if (cur > k) {
            cout << "Impossible\n";
            return;
        }
        if (cur == k) {
            cout << s << '\n';
            return;
        }
    }

    string t;
    F(o, n, 15) {
        int full = (1 << o) - 1;
        F(i, 0, full) {
            t = cvt(i, o-1);
            if (check(t)) {
                cout << t << '\n';
                return;
            }
        }
    }
    cout << "Impossible\n";
}
bool Med;
signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    FIO
    int T = 1; cin >> ID >> T;
    F(_, 1, T) sol();
//     MLE
    return 0;
}
