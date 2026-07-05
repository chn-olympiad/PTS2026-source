#include <iostream>

using namespace std;

const int N = 1000;

int n, m, a[N], b[N], tmp[N], f[105][105][2], from[105][105][2];

bool check(int l, int r) {
    for(int i = l; i <= r; i++) {
        if(tmp[i] != b[i - l + 1]) {
            return 0;
        }
    }

    return 1;
}

void solve() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    for(int i = 1; i <= m; i++) {
        cin >> b[i];
    }

    if(m == 1) {
        int res = 0;

        for(int i = 1; i <= n; i++) {
            res ^= a[i];
        }

        if(res != b[1]) {
            cout << "No\n";
        } else {
            cout << "Yes\n";
            for(int i = 1; i < n; i++) {
                cout << 1 << ' ';
            }
        }

        return ;
    }

    if(n == m) {
        for(int i = 1; i <= n; i++) {
            if(a[i] != b[i]) {
                cout << "No\n";
                return ;
            }
        }
        cout << "Yes\n\n";
        return ;
    }

    if(n - m <= 20) {
        for(int s = 0; s < (1 << (n - m)); s++) {
            int l = n + 1, r = n + n;

            for(int i = 1; i <= n; i++) {
                tmp[i + n] = a[i];
            }
            // cout << s << '\n';
            // for(int i = l; i <= r; i++) {
            //     cout << tmp[i] << ' ';
            // }
            // cout << '\n';

            for(int i = 0; i < n - m; i++) {
                if((s >> i) & 1) {
                    tmp[--l] = (tmp[r] ^ tmp[r - 1]);
                    r -= 2;
                } else {
                    tmp[++r] = (tmp[l] ^ tmp[l + 1]);
                    l += 2;
                }
            }

            if(check(l, r)) {
                cout << "Yes\n";
                for(int i = 0; i < (n - m); i++) {
                    cout << ((s >> i) & 1) + 1 << ' ';
                }
                cout << '\n';
                return ;
            }
        }
        cout << "No\n";

        return ;
    }
    cout << "No\n";
}

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int _C, _T;

    cin >> _C >> _T;

    while(_T--) {
        solve();
    }
}