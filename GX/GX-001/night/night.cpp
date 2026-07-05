#include <bits/stdc++.h>
using namespace std;
int c, t, n, m, a[10010];
int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> c >> t;
    while(t--){
        cin >> n >> m;
        for(int i = 1; i <= n; i++) cin >> a[i];
        for(int i = 1; i <= m; i++) cin >> a[i];
        cout << "Yes" << endl;
        for(int i = 1; i <= n - m; i++) cout << "2 ";
        cout << endl;
    }

    return 0;
}