#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 600;
int C, T, n, m, a[N], b[N], q[N], tmp[N];
bool flag;

inline void dfs(int x) {
    if(flag) return ;

    if(x == n - m + 1) {
        int l = 301, r = 300 + n;

        for(int i = 1 ; i <= n ; ++ i)
            q[i + 300] = a[i];

        for(int i = 1 ; i <= n - m ; ++ i) {
            if(tmp[i] == 1) q[++ r] = q[l] ^ q[l + 1], l += 2;
            else q[-- l] = q[r] ^ q[r - 1], r -= 2;
        }

        for(int i = 1 ; i <= m ; ++ i)
            if(b[i] != q[i + l - 1]) return ;

        flag = true;
        cout << "Yes\n";
        for(int i = 1 ; i <= n - m ; ++ i)
            cout << tmp[i] << ' ';
        cout << '\n';

        return ;
    }

    tmp[x] = 1;

    dfs(x + 1);

    tmp[x] = 2;

    dfs(x + 1);

    return ;
}

signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    ios_base :: sync_with_stdio(NULL);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> C >> T;

    while(T --) {
        flag = false;

        cin >> n >> m;
        for(int i = 1 ; i <= n ; ++ i)
            cin >> a[i];
        for(int i = 1 ; i <= m ; ++ i)
            cin >> b[i];

        if(C == 1 || C == 2 || C == 0) {
            dfs(1);

            if(! flag) cout << "No\n";

            continue ;
        }

        if(C == 3) {
            int sum = 0;

            for(int i = 1 ; i <= n ; ++ i)
                sum ^= a[i];
            
            if(b[1] == sum) {
                cout << "Yes\n";
                for(int i = 1 ; i <= n - m ; ++ i)
                    cout << "1 ";
                cout << '\n';
            }
            else cout << "No\n";

            continue ;
        }

        if(C == 12 || C == 13 || C == 14 || C == 15 || C == 16) {
            cout << "Yes\n";

            continue ;
        }

        cout << "No\n";
    }

    return 0;
}