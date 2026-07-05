#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 255;
int c, T, n, m, a[N], b[N], ans[N];
bool vict = false;
deque<int> A, B;
void dfs(int u) {
    if (vict) return ;
    if (u == n - m + 1) {
        B = A; int it = 1;
        while (B.size()) a[it ++ ] = B.front(), B.pop_front();
        for (int i = 1; i <= m; i ++ ) if (a[i] != b[i]) return ;
        vict = true;
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i ++ ) cout << ans[i] << ' '; cout << '\n';
        return ;
    }
    int a1 = A.front(); A.pop_front(); int a2 = A.front(); A.pop_front(); A.push_back(a1 ^ a2);
    ans[u] = 1; dfs(u + 1);
    A.pop_back(), A.push_front(a2), A.push_front(a1);
    int b1 = A.back(); A.pop_back(); int b2 = A.back(); A.pop_back(); A.push_front(b1 ^ b2);
    ans[u] = 2; dfs(u + 1);
    A.pop_front(), A.push_back(b2), A.push_back(b1);
}
void solve_A() {
    vict = false; A.clear();
    memset(ans, 0, sizeof ans);
    for (int i = 1; i <= n; i ++ )
        A.push_back(a[i]);
    dfs(1);
    if (!vict) cout << "No\n";
}
void solve_C() {
    for (int i = 1; i <= n; i ++ ) 
        if (a[i] != b[i]) {cout << "No\n"; return ;}
    cout << "Yes\n" << "\n"; return ;
}
void solve_B() {
    int sum = 0;
    for (int i = 1; i <= n; i ++ ) sum ^= a[i];
    if (sum == b[1]) {
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i ++ ) cout << 1 << ' ';
        cout << '\n';
    } else cout << "No\n";
}
void solve_D() {
    int sum = 0;
    for (int i = 1; i <= n; i ++ ) sum ^= a[i];
    if (sum == b[1] ^ b[2]) {
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i ++ ) cout << 1 << ' ';
        cout << '\n';
    } else cout << "No\n";
}
signed main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> c >> T;
    while (T -- ) {
        cin >> n >> m;
        for (int i = 1; i <= n; i ++ ) cin >> a[i];
        for (int i = 1; i <= m; i ++ ) cin >> b[i];
        if (n == m) solve_C();
        else if (m == 1) solve_B();
        else if (c == 1 || c == 2) solve_A();
        else if (m == 2) solve_D();
        else cout << "No\n";
    }
    return 0;
}
/*
I always memorize the past.
Finally,it comes to the destination.
But,as a traveller,don't forget to start Genshin.
*/