#include <bits/stdc++.h>
using namespace std;
#define int long long
#define MAXN 255

bool St;

int cid, t, n, m; int a[MAXN], b[MAXN];

namespace sol1{
    void sol(){
        for (int i(0); i<(1<<(n-m)); ++i){
            deque<int> res; for (int i(1); i<=n; ++i) res.push_back(a[i]);
            for (int j(0); j<n-m; ++j){
                if (i>>j&1){int a(res[0]); res.pop_front(); int b(res[0]); res.pop_front(); res.push_back(a^b);}
                else{int a(res.back()); res.pop_back(); int b(res.back()); res.pop_back(); res.push_front(a^b);}
            }
            bool fl(0); for (int i(0); i<m; ++i) if (res[i] ^ b[i+1]){fl = 1; break;} if (fl) continue;
            cout << "Yes\n"; for (int j(0); j<n-m; ++j) cout << !(i>>j&1)+1 << ' '; cout << '\n'; return;
        }
        cout << "No\n";
    }
}

bool Ed;

signed main(){
    freopen("night.in", "r", stdin); freopen("night.out", "w", stdout);
    // cerr << (&St-&Ed)/1024.0/1024.0 << '\n';
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    for (cin >> cid >> t; t; --t){
        cin >> n >> m; for (int i(1); i<=n; ++i) cin >> a[i]; for (int i(1); i<=m; ++i) cin >> b[i];
        if (m == 1){
            int res(0); for (int i(1); i<=n; ++i) res ^= a[i]; cout << (res == b[1] ? "Yes" : "No") << '\n';
            if (res == b[1]){for (int i(1); i<=n-m; ++i) cout << "1 "; cout << '\n';}
        }else if (max(n, m) <= 16) sol1::sol();
        else{
            int res(0); for (int i(1); i<=n; ++i) res ^= a[i]; for (int i(1); i<=m; ++i) res ^= b[i]; cout << (res ? "No" : "Yes") << '\n';
            for (int i(1); i<=n-m; ++i) cout << "1 "; cout << '\n';
        }
    }

    return 0;
}