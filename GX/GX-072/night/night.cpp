#include<bits/stdc++.h>
using namespace std;
const int N = 5e3+5;
#define ll long long
int TEST;
namespace Starfruit{
    int n, m, a[100], b[100];
    string s, ans;
    void dfs(int u, int l, int r){
        if (u > n - m){
            bool f = 1;
            for (int i = 1;i <= m;i++){
                if (a[i + l - 1] != b[i]){
                    f = 0;
                    break;
                }
            }
            if (f){
                ans = s;
            }
            return;
        }
        s += "1";
        int x = a[l], y = a[l + 1], z = a[r + 1];
        a[r + 1] = a[l] ^ a[l + 1];
        dfs(u + 1, l + 2, r + 1);
        s.pop_back();
        a[l] = x, a[l + 1] = y, a[r + 1] = z;
        x = a[l - 1], y = a[r - 1], z = a[r];
        a[l - 1] = a[r] ^ a[r - 1];
        s += "2";
        dfs(u + 1, l - 1, r - 2);
        s.pop_back();
        a[l - 1] = x, a[r - 1] = y, a[r] = z;
    }
    void Supernova(){
        cin >> n >> m;
        for (int i = 30;i <= 29 + n;i++) cin >> a[i];
        for (int i = 1;i <= m;i++) cin >> b[i];
        if (n == m){
            bool f = 1;
            for (int i = 1;i <= m;i++){
                if (a[29 + i] != b[i]){
                    f = 0;
                    break;
                }
            }
            if (f){
                cout << "Yes\n\n";
            }
            else{
                cout << "No\n";
            }
            return;
        }
        ans = "";
        s = "";
        dfs(1, 30, 29 + n);
        if (ans.size() > 0){
            cout << "Yes\n";
            for (char i : ans) cout << i << ' ';
            cout << '\n';
        }
        else{
            cout << "No\n";
        }
    }
}
namespace Passionfruit{
    int n, m, a[1000], b[1000], sum;
    void Patheon(){
        cin >> n >> m;
        sum = 0;
        for (int i = 1;i <= n;i++) cin >> a[i], sum ^= a[i];
        for (int i = 1;i <= m;i++) cin >> b[i];
        if (b[1] == sum){
            cout << "Yes\n";
            for (int i = 1;i < n;i++) cout << "1 ";
            cout << '\n';
        }
        else{
            cout << "No\n";
        }
    }
}
signed main(){
    cin.tie(0)->sync_with_stdio(false);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int T = 1;
    cin >> TEST >> T;
    while (T--){
        if (!TEST) Passionfruit::Patheon();
        if (1 <= TEST && TEST <= 2) Starfruit::Supernova();
        if (TEST == 3) Passionfruit::Patheon();
    }
    return 0;
}
/*
      ↘
  →→→↗ ↘
--------↘
         ↘        →→→→→→→→↘
          ↘      ↗         ↘
           ↘→→→→↗           ↘
         ----------         ------------

ultra!!!!!!
*/