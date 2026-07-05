#include <bits/stdc++.h>
#define int long long
#define N 505
using namespace std;
string s, ans;
int a[N], b[N], n, m;
void work1() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= m; i++) cin >> b[i];
    int res = 0;
    for(int i = 1; i <= n; i++) res ^= a[i];
    if(res != b[1]) cout << "No\n";
    else {
        cout << "Yes\n";
        for(int i = 1; i <= n-m; i++) cout << 1 << ' ';
        cout << '\n';
    }
    return;
}
signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int C, T;
    cin >> C >> T;
    if(C == 3) while(T--) work1();
    return 0;
}
//night