#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define pf pus_front
#define ppb pop_back
#define ppf pop_front
#define pii pair<int, int>
#define pdd pair<double, double>
#define fi first
#define se second
#define mod 998244353
#define Mod 1000000007
#define inf 1000000000000000000
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int N = 210;
int n, k, cas;
string s;
int ans, l;
int pp[N];
void solve13() {
    int m = 0;
    for (auto ch : s) m = (m << 1) + ch - '0';
    ans = -1, l = 0;
    for (int t = 1; t <= 15; t++) {
        for (int i = 0; i < (1 << t); i++) {
            int sum = 0;
            for (int j = 0; j < t; j++) sum = (sum << 1) + ((1 << j) & i);
            int cnt = 0;
            for (int len = 1; len <= t; len++) {
                for (int j = 0; j <= t - len; j++) {
                    int x = (i >> j) & ((1 << len) - 1), y = m;
                    if (len < n) x <<= (n - len);
                    else y <<= (len - n);
                    if (x < y || (x == y && len < n)) cnt++;
                }
            }
            if (cnt == k) ans = i, l = t;
        }
        if (ans != -1) break;
    }
    if (ans == -1) return cout << "Impossible\n", void();
    for (int i = l; i; i--) cout << ((ans >> i - 1) & 1);
    cout << '\n';
}
void init() {
    for (int i = 1; i < N; i++) pp[i] = i * (i + 1) / 2;
}
void solve46() {
    vector<int> a;
    vector<int> v;
    if (k >= n * (n - 1) / 2) {
        int x = (k - n * (n - 1) / 2) / (n - 1);
        k -= x * (n - 1);
        for (int i = 1; i < n; i++) a.pb(0);
        for (int i = 1; i <= x; i++) a.pb(0);
        if (!k) {
            for (auto t : a) cout << t;
            cout << '\n';
            return;
        } else a.pb(0);
    } else return cout << "Impossible\n", void();
    for (int i = N - 1; i >= 1; i--) while (k >= pp[i]) k-=pp[i], v.pb(i);
    int ll = v.size();
    for (int i = 0; i < ll; i++) {
        for (int j = 1; j <= v[i]; j++) a.pb(0);
        if (i != ll - 1) a.pb(1);
    }
    if (a.empty()) cout << "Impossible\n";
    else {
        for (auto x : a) cout << x;
        cout << '\n';
    }
}
void solve79() {
    if (k <= n * (n - 1) / 2) {
        int sum = 0;
        for (int i = 1; i < n; i++) {
            sum += i;
            if (sum == k) {
                for (int j = 1; j <= i; j++) cout << 0;
                cout << '\n';
                return;
            }
        }
        cout << "Impossible\n";
        return;
    }
    int sum = n * (n - 1) / 2;
    for (int i = 1; sum <= k; i++) {
        sum += n - 1;
        if (sum <= k && k <= sum + i) {
            for (int j = 1; j <= n + k - sum - 1; j++) cout << 1;
            for (int j = n + k - sum; j <= n + i - 1; j++) cout << 0;
            cout << '\n';
            return;
        }
        sum += i;
    }
    cout << "Impossible\n";
}
void solve() {
    cin >> n >> k >> s;
    if (cas >= 1 && cas <= 3) solve13();
    else if (cas >= 4 && cas <= 6) solve46();
    else if (cas >= 7 && cas <= 9) solve79();
    else cout << "Impossible\n";
}

signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    init();
    int T = 1;
    cin >> cas >> T;
    while (T--) solve();
    return 0;
}
