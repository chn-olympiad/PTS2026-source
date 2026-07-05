#include <bits/stdc++.h>
using namespace std;

#define file(name) freopen(#name".in", "r", stdin), freopen(#name".out", "w", stdout)
#define _f(i, a, b) for(int i = a; i <= b; ++i)
#define _d(i, a, b) for(int i = a; i >= b; --i)
using ll = long long;
using pii = pair<int, int>;
#define fi first
#define se second
#define all(container) container.begin(), container.end()

constexpr int N = 255;

int c, tt, n, m, stk[N], tp, as[N], ttt;
bool ans;
vector<int> a, b;

void dfs(vector<int> a, int n) {
    if(ans || n < m) return ;
    if(n == m) {
        bool flg = 1;
        _f(i, 0, n - 1) if(a[i] != b[i]) {
            flg = 0;
            break;
        }
        if(flg) ans = 1, memcpy(as, stk, sizeof as), ttt = tp;
        return ;
    }
    stk[++tp] = 1;
    vector<int> bb(a.begin() + 2, a.end());
    bb.emplace_back(a[0] ^ a[1]);
    dfs(bb, n - 1);
    stk[tp] = 2;
    vector<int> c;
    c.emplace_back(a[n - 1] ^ a[n - 2]);
    _f(i, 0, n - 3) c.emplace_back(a[i]);
    dfs(c, n - 1);
    --tp;
}


void solve() {
    if(c >= 1 && c <= 2) {
        ans = 0, tp = 0;
        cin >> n >> m;
        a.clear(), b.clear();
        _f(i, 0, n - 1) {
            int x; cin >> x;
            a.emplace_back(x);
        }
        _f(i, 0, m - 1) {
            int x; cin >> x;
            b.emplace_back(x);
        }
        dfs(a, n);
        if(ans) {
            cout << "Yes\n";
            _f(i, 1, ttt) cout << as[i] << ' ';
            cout << '\n';
        } else cout << "No\n";
        return ;
    }
    if(c == 3) {
        cin >> n >> m;
        int x = 0, v = 0;
        _f(i, 1, n){
            cin >> x, v ^= x;
        }
        cin >> x;
        if(v == x) {
            cout << "Yes\n";
            _f(i, 1, n - 1) cout << 1 << ' ';
            cout << '\n';
        } else cout << "No\n";
        return ;
    }
}

signed main() {
    file(night);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    cin >> c >> tt;
    while(tt--)
    solve();
    return 0;
}