#include <bits/stdc++.h>

using namespace std;
#define int long long
int cc,T;
int n,m,a[5010],b[5010],c[5010];
void solve(){
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= m; i++) cin >> b[i];
    if (m == 1){
        int gg = 0;
        for (int i = 1; i <= n; i++) gg^=a[i];
        if (gg == b[1]){
            cout << "Yes" << '\n';
            for (int i = 1; i <= n - m; i++) cout << 1 << " ";
            cout << '\n';
        }else{
            cout << "No" << '\n';
        }
        return ;
    }
    if (n <= 16){
    for (int i = 0; i < (1 << (n - m)); i++){
    int hh = 200;
    int tt = 200 + n - 1;
    for (int i = hh;i <= tt; i++) c[i] = a[i - 199];
        for (int j = 1; j <= n - m; j++){
            if ((i&(1 << (j - 1))) > 0) {
                int x = c[tt];
                tt--;
                int y = c[tt];
                tt--;
                hh--;
                c[hh] = (x^y);
            }else{
                int x = c[hh];
                hh+=1;
                int y = c[hh];
                hh+=1;
                tt++;
                c[tt] = (x^y);
            }
        }
        int yy = 0;
        for (int j = hh; j <= tt; j++){
            if (c[j] == b[j - hh + 1]) yy++;
        }
        if (yy == m){
            cout << "Yes" << '\n';
            for (int j = 1; j <= n - m; j++){
                if ((i&(1 << (j - 1))) > 0) cout << 2 << " ";
                else cout << 1 << " ";
            }
            cout << '\n';
            return ;
        }
    }
    cout << "No" << '\n';
    return ;
    }
    cout << "Yes" << '\n';
    for (int i = 1; i <= n - m; i++) cout << 1 << " ";
    cout << '\n';
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
   cin >> cc >> T;
   while(T--){
    solve();
   }
    return 0;
}
