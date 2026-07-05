#include<bits/stdc++.h>
using namespace std;
const int N = 255, M = 255;

namespace {
int c, T;
int n, m;
int a[N], b[M];

void sol() {
    cin >> n >> m;
    int s = 0;
    for(int i = 1; i <= n; ++i) cin >> a[i], s ^= a[i];
    for(int i = 1; i <= m; ++i) cin >> b[i], s ^= b[i];
    if(!s) {
        cout << "Yes\n";
        for(int i = 1; i <= n - m; ++i) cout << 1 << ' ';
        cout << '\n';
    }
    else cout << "No\n";
}

void MAIN() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin >> c >> T;
    while(T--) sol();
}
}

int main() {
    MAIN();
    return 0;
}