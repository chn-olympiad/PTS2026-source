#include <bits/stdc++.h>

#define fst first
#define snd second

const long long IMX = 1ll << 30;
const long long LMX = 1ll << 60;

const long long MOD1 = 998244353;
const long long MOD2 = 1000000007;
const long long MOD3 = 1000000009;

using namespace std;
using ll = long long;
using ld = long double;
const int N = 255, M = 255;
int Testid, T, n, m;
int a[N], b[M], tmp[N], res[N];
bool flag = 0;
void dfs(int cur) {
    if (flag) return ;
    if (cur > n - m) {
        int l = n - m + 1, r = 2 * n - m;
        bool tag = 1;
        for (int i = l; i <= r; i++) tmp[i] = a[i - l + 1];
        for (int i = 1; i <= n - m; i++) {
            if (res[i] == 1) {
                tmp[++r] = tmp[l] ^ tmp[l + 1];
                l += 2;
            }
            else {
                tmp[--l] = tmp[r] ^ tmp[r - 1];
                r -= 2;
            }
        }
        for (int i = l; i <= r; i++) { if (tmp[i] != b[i - l + 1]) tag = 0; }
        if (tag) { 
            cout << "Yes\n"; 
            for (int i = 1; i <= n - m; i++) cout << res[i] << ' '; 
            cout << '\n', flag = 1; 
        }
        return ;
    }
    res[cur] = 1;
    dfs(cur + 1);
    res[cur] = 2;
    dfs(cur + 1);
}
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios :: sync_with_stdio(0);
    cin.tie(nullptr);
    cin >> Testid >> T;
    while (T--) {
        flag = 0;
        cin >> n >> m;
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= m; i++) cin >> b[i];
        if (Testid == 3) {
            ll sum1 = 0, sum2 = 0;
            for (int i = 1; i <= n; i++) sum1 ^= a[i], sum2 ^= b[i];
            if (sum1 == sum2) {
                cout << "Yes\n";
                for (int i = 1; i <= n - m; i++) cout << "1 ";
                cout << '\n';
            }
            else cout << "No\n";
        }
        else {
            dfs(1);
            if (!flag) cout << "No\n";
        }
    }
    return 0;
}