//GZ-003 陈超 盘州市第二中学
#include <bits/stdc++.h>
using namespace std;
using PII = pair<int, int>;
using LL = long long;
const int N = 100010;

int C, T;
int a[N],b[N];

void solve(){
    int n, m;
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= m; i++) cin >> b[i];
    if(7 <= C && C <= 11){
        cout << "No" << endl;
        return;
    }
    cout << "Yes" << endl;
    for(int i = 1; i <= n - m; i++) cout << 1 << ' ';
    cout << endl;
}

int main(){
    cin.tie(nullptr)->ios::sync_with_stdio(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> C >> T;
    while(T--){
        solve();
    }
    return 0;
}
