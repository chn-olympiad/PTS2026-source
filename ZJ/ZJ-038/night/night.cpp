#include<bits/stdc++.h>
using namespace std;
using i64 = long long;
int c, T;
int n, m;
int a[505], b[505];
int d[505];
signed main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin >> c >> T;
    while(T--){
        cin >> n >> m;
        for(int i = 1; i <= n; i++)cin >> a[i];
        for(int i = 1; i <= m; i++)cin >> b[i];
        if(m == 1){
            int sum = 0;
            for(int i = 1; i <= n; i++)sum ^= a[i];
            if(sum == b[1]){
                cout << "Yes\n";
                for(int i = 1; i <= n-m; i++)cout << 1 << " ";
                cout << "\n";
            }else{
                cout << "No\n";
            }
        }else{
            int op = 0;
            for(int i = 0; i < 1<<n-m; i++){
                int l = 50, r = 50;
                for(int j = 1; j <= n; j++)d[r++] = a[j];
                r--;
                for(int k = 0; k < n-m; k++){
                    if(i>>k&1){
                        d[l-1] = d[r]^d[r-1];
                        r -= 2;
                        l--;
                    }else{
                        d[r+1] = d[l]^d[l+1];
                        l += 2;
                        r++;
                    }
                }
                int ok = 1;
                for(int p = l; p <= r; p++){
                    if(d[p] != b[p-l+1])ok = 0;
                }
                if(ok){
                    cout << "Yes\n";
                    for(int j = 1; j <= n-m; j++)cout << (i>>j-1&1)+1 << " ";
                    cout << "\n";
                    op = 1;
                    break;
                }
            }
            if(!op){
                cout << "No\n";
            }
        }
    }
    return 0;
}