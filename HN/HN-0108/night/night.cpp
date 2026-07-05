#include <algorithm>
#include <iostream>
#include <cstring>
#include <climits>
#include <stdio.h>
#include <vector>
#include <cmath>
#include <queue>
#define ll long long
#define endl '\n'

using namespace std;
const int N = 259;
int c, T, n, m, a[N], b[N];
int arr[N];

inline void opt1(int len) {
    arr[len + 1] = arr[1] ^ arr[2];
    for (int i = 1; i < len; i ++)
        arr[i] = arr[i + 2];
}
inline void opt2(int len) {
    arr[0] = arr[len] ^ arr[len - 1];
    for (int i = len - 1; i > 0; i --)
        arr[i] = arr[i - 1];
}

inline void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i ++)
        cin >> a[i];
    for (int i = 1; i <= m; i ++)
        cin >> b[i];
    if (c == 3) {
        ll sum = 0;
        for (int i = 1; i <= n; i ++)
            sum ^= a[i];
        if (sum == b[1]) {
            cout << "Yes" << endl;
            for (int i = 1; i < n; i ++)
                cout << "1 ";
            cout << endl;
        }else cout << "No" << endl;
        return void();
    }else if (c <= 2) {
        for (int i = 0; i < (1 << (n - m)); i ++) {
            for (int j = 1; j <= n; j ++) arr[j] = a[j];
            for (int j = 1; j <= (n - m); j ++)
                if ((i >> j - 1) & 1) opt2(n - j + 1);
                else opt1(n - j + 1);
            int flag = 1;
            for (int j = 1; j <= m; j ++) 
                if (arr[j] != b[j]) {
                    flag = 0;
                    break;
                }
            if (flag == 1) {
                cout << "Yes" << endl;
                for (int j = 1; j <= n - m; j ++)
                    if ((i >> j - 1) & 1) cout << "2 ";
                    else cout << "1 ";
                cout << endl;
                return void();
            }
        }
        cout << "No" << endl;
        return void();
    }else return cout << "Yes" << endl, void();
}

int main() {

    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    cin >> c >> T;
    while (T --) {
        solve();
    }

    return 0;
}
