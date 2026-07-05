#include <iostream>
using namespace std;
namespace one{
    int n , m , cases;
    string s;
    bool check(string t){
        int k = t.size() , ret = 0;
        bool flag = 0;
        for (int i = 0;i < k;i++){
            for (int j = 0;j < n && i + j < k;j++){
                if (t[i + j] < s[j]){
                    ret += k - i - j;
                    break;
                }
                else if (t[i + j] > s[j]) break;
                else if (j == n - 1) flag = 1;
                else ++ret;
            }
        }
        
        return ret == m && flag;
    }
    void solve(){
        cin >> cases;
        while (cases--){
            cin >> n >> m >> s;
            string t = "";
            // cout << cases << '\n';
            bool flag = 0;
            for (int len = 0;len <= 15;len++){
                for (int i = 0;i <= (1 << len) - 1;i++){
                    t = "";
                    for (int j = 0;j < len;j++){
                        t += char(((i >> j) & 1) + '0');
                    }
                    if (check(t)){
                        cout << t << '\n';
                        flag = 1;
                        break;
                    }
                }
                if (flag) break;
            }
            if (!flag) cout << "Impossible\n";
        }
    }
}
namespace two{
    const int N = 2005;
    int n , m , cases , a[N] , f[N] , g[N];
    string s;
    void solve(){
        cin >> cases;
        while (cases--){
            cin >> n >> m;
            cin >> s;
            if (m <= n * (n + 1) / 2 || !n) cout << "Impossible\n";
            else{
                for (int i = 1;i <= 2000;i++){
                    if (i < n) a[i] = i * (i + 1) / 2;
                    else{
                        a[i] = 0;
                        for (int j = 1;j <= i;j++) a[i] += min(n - 1 , i - j + 1);
                    }
                }
                // for (int i = 1;i <= 70;i++) cout << a[i] << ' ';
                // cout << '\n';
                f[0] = -1;
                for (int i = 1;i <= m;i++){
                    f[i] = f[i - 1] + 2;
                    g[i] = 1;
                    for (int j = 2;j <= 2000 && a[j] <= i;j++){
                        if (i >= a[j] && j + 1 + f[i - a[j]] <= f[i]){
                            f[i] = j + 1 + f[i - a[j]];
                            g[i] = j;
                        }
                    }
                }
                int x = m;
                while (x){
                    for (int i = 1;i <= g[x];i++) cout << '0';
                    x -= a[g[x]];
                    if (x) cout << '1';
                    // cout << g[x] << '\n';
                    // x -= a[g[x]];
                }
                cout << '\n';
            }
        }
    }
}
namespace three{
    const int N = 2005;
    int n , m , cases , a[N] , f[N] , g[N];
    string s;
    void solve(){
        cin >> cases;
        while (cases--){
            cin >> n >> m;
            cin >> s;
            for (int i = 1;i <= 100;i++){
                a[i] = 0;
                for (int j = 1;j <= i;j++) a[i] += max(i - j - n + 2 , 0);
                if (a[i] <= 100) cout << a[i] << '\n';
            }
            f[0] = -1;
            for (int i = 1;i <= m;i++){
                f[i] = 1e9;
                for (int j = 1;j <= 100 && a[j] <= i;j++){
                    if (f[i] > f[i - a[j]] + j + 1){
                        f[i] = f[i - a[j]] + j + 1;
                        g[i] = j;
                    }
                }
                // cout << f[i] << ' ' << g[i] << '\n';
            }
            bool flag = 0;
            for (int i = 1;i <= 200;i++){
                if (i * (i + 1) / 2 <= m) continue;
                if (i >= f[i * (i + 1) / 2 - m]){
                    flag = 1;
                    int x = i * (i + 1) / 2 - m;
                    while (x){
                        for (int j = 1;j <= g[x];j++) cout << '1';
                        x -= a[g[x]];
                        if (x) cout << '0';
                    }
                    // for (int j = 1;j <= i - f[i * (i + 1) / 2 - m];j++) cout << '0';
                    cout << '\n';
                    break;
                }
            }
            if (!flag){
                cout << "Impossible\n";
            }
        }
    }
}
int main(){
    freopen("string.in" , "r" , stdin);
    freopen("string.out" , "w" , stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int caseid;
    cin >> caseid;
    if (caseid <= 3) one::solve();
    else if (caseid == 4 || caseid == 5 || caseid == 6) two::solve();
    else if (caseid == 7 || caseid == 8 || caseid == 0) three::solve();
    return 0;
}