#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 250;
int C, T, n, m, a[N + 5], b[N + 5];

int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int xa, xb;
    cin.tie(0)->sync_with_stdio(0);
    cin >> C >> T;
    while(T --){
        cin >> n >> m;
        xa = xb = 0;
        for(int i = 1; i <= n; ++ i){
            cin >> a[i];
            xa ^= a[i];
        }
        for(int i = 1; i <= m; ++ i){
            cin >> b[i];
            xb ^= b[i];
        }
        if(xa == xb){
            cout << "Yes\n";
            srand(time(NULL));
            for(int i = 0; i < n - m; ++ i) cout << (rand() & 1) + 1 << ' ';
            cout << '\n';
        }
        else cout << "No\n";
    }
}
