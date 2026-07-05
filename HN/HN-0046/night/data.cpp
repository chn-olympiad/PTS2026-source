#include<bits/stdc++.h>
using namespace std;
int main() {
    freopen("night.in", "w", stdout);
    int sid = 7, T = 30, n = 250, m = 130;
    cout << sid << ' ' << T << endl;
    for (int i = 1; i <= T; i++) {
        cout << n << ' ' << m << endl;
        for (int j = 1; j <= n; j++) cout << (j <= 3) << ' ';
        cout << endl;
        for (int j = 1; j <= m; j++) cout << (j <= 3) << ' ';
        cout << endl;
    }
    return 0;
}