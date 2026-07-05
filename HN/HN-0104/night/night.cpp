#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 255;
int C, t, n, m, a[N], b[N], c[N], d[N], ans, CXM[N], SBD[N], cnt;
bool WXH;

void solve (){
    cin >> n >> m;
    for (int i = 1; i <= n; ++ i){
        cin >> a[i];
    }
    for (int i = 1; i <= m; ++ i){
        cin >> b[i];
    }
    if (n == m){
        sort(a + 1, a + n + 1);
        sort(b + 1, b + m + 1);
        bool vis = 0;
        for (int i = 1; i <= n; ++ i){
            if (a[i] != b[i]){
                cout << "No\n";
                vis = 1;
                break;
            }
        }
        if (! vis){
            cout << "Yes\n" << '\n';
        }
        return ;
    }
    if (C == 3){
        ans = a[1];
        for (int i = 2; i <= n; ++ i) ans ^= a[i];
        if (ans != b[1]){
            cout << "No\n";
        } else{
            cout << "Yes\n";
            for (int i = 1; i < n; ++ i) cout << 1 << '\n';
        }
        return ;
    }
    if (C <= 2){
        WXH = 0;
        for (int i = 0; i < (1 << (n - m)); ++ i){
            for (int j = 1; j <= n; ++ j) c[j] = d[j] = a[j];
            int len = n;
            for (int j = 1; j <= n - m; ++ j){
                int tmp = (i >> (n - m - j)) & 1;
                ++ tmp;
                SBD[j] = tmp;
                if (tmp == 1){
                    a[len - 1] = d[1] ^ d[2];
                    for (int k = 3; k <= len; ++ k) a[k - 2] = d[k];
                } else{
                    a[1] = d[len] ^ d[len - 1];
                    for (int k = 1; k < len - 1; ++ k) a[k + 1] = d[k];
                }
                -- len;
                for (int k = 1; k <= len; ++ k) d[k] = a[k];
            }
            bool SBJ = 0;
            for (int j = 1; j <= m; ++ j){
                if (a[j] != b[j]){
                    SBJ = 1;
                    break;
                }
            }
            if (! SBJ){
                WXH = 1;
                break;
            }
            for (int j = 1; j <= n; ++ j) a[j] = c[j];
        }
        if (WXH){
            cout << "Yes\n";
            for (int i = 1; i <= n - m; ++ i) cout << SBD[i] << ' ';
            cout << '\n';
        } else{
            cout << "No\n";
        }
    }
    return ;
}
signed main (){
   freopen("night.in", "r", stdin);
   freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin >> C >> t;
    while (t --) solve();
    return 0;
}
